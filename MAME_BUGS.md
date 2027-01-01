# Bugs of MAME

Bugs of MAME found while working with WEGA and ZEUS, one chapter each, kept for a later pull request. None of them is a bug of this repository.

## 1. A hunk of zeros is lost when a hard disk has a `.dif`

**State:** found 2027-01-01 with MAME 0.289; not reported, the fix below not tested. Whether it is known to the MAME project was not looked up.

**Where:** `chd_file::write_hunk` in `src/lib/util/chd.cpp`, the code all machines share; not specific to the System 8000.

### What happens

A hard disk given as a compressed CHD cannot be written. MAME (`src/devices/imagedev/harddriv.cpp`, `open_disk_diff`) then makes a differencing file, `NAME.dif`, with the CHD as its parent, and writes there.
When the guest writes a hunk that is all zeros and not yet in the `.dif`, MAME drops the write and reports success. Later the guest reads the old contents of the parent in its place. There is no message.

### Cause

Writing and reading take a hunk without a map entry for different things.

`write_hunk` takes it for zeros:

```cpp
	// if not, allocate one now
	if (rawentry == 0)
	{
		// first make sure we need to allocate it
		const bool all_zeros = ...

		// if it's all zeros, do nothing more
		if (all_zeros)
			return std::error_condition();
```

`read_hunk` (version 5, uncompressed) takes it for "as in the parent", when there is one:

```cpp
	if (blockoffs != 0)
		return file_read(blockoffs, dest, m_hunkbytes);
	else if (UNEXPECTED(m_parent_missing))
		return std::error_condition(error::REQUIRES_PARENT);
	else if (m_parent)
		return m_parent->read_hunk(hunknum, dest);
	else
		memset(dest, 0, m_hunkbytes);
```

The short cut in `write_hunk` is right only for a CHD without a parent.

### When it does damage

All of these together:

1. the disk has a `.dif` (a CHD with a parent);
2. a whole hunk (here 4096 bytes, 8 blocks) is zeros when it is written;
3. the hunk is not in the `.dif` yet;
4. the parent has something else than zeros there.

If another block of the same hunk is written later, the hunk does get into the `.dif`, but together with the old contents of the parent: the damage is then permanent.

### How it was found

The native build of ZEUS 3.3 on the machine `s8000`, from a compressed CHD, stopped with `ld: lp_ban.o: Local symbol botch`.

- Block 22 of `lp_ban.o` should be all zeros. It began with `0032 0000f20c 0000f2fb 0000f2eb ...`: the number 50 and 50 block numbers, a link block of the free list of the file system, which had been there before the file was written.
- The hunk of this block was not in the `.dif`; what was read was byte for byte the block of the parent.
- `table3.o`, `ni.o`, `troff` and `plzsys` had the same damage, the hunks by then in the `.dif` with the contents of the parent. `codgen`, `nroff` and `cmp.n.t.m`, made from damaged files, were wrong in turn. In every damaged block of the
  free list the right contents were 512 zeros.
- The native build of WEGA, on an uncompressed CHD (no `.dif`), had no such fault.

### Proposed fix

Take the short cut only without a parent:

```cpp
		// without a parent a missing hunk reads as zeros: nothing to do
		if (all_zeros && !m_parent && !m_parent_missing)
			return std::error_condition();
```

A test for the pull request: a parent CHD with a hunk that is not zeros, a differencing CHD on it, write zeros to that hunk, close, open again, read: zeros are expected, the contents of the parent come.

### Way round

Use an uncompressed CHD: MAME writes into the CHD itself and makes no `.dif`.

    chdman info -i DISK.chd                                          # must say "Compression: none"
    chdman copy -i OLD.chd -o NEW.chd -c none                        # a compressed CHD
    chdman copy -i NAME.dif -ip NAME.chd -o NEW.chd -c none          # a CHD together with its .dif

The last one keeps the damage that is already there. The disks of the release are made uncompressed (`host/release/release.sh`, `host/release/zeus-images.sh`).
