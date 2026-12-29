# 195 WEGA 3.1 complete: the squashed merge, the tag `v3.1-wega`, the quirks as GitHub issues

## Status

done 2026-12-22 (owner): master holds WEGA 3.1 as one commit with the tag `v3.1-wega`, the release on GitHub has the artifacts of `build/out/wega`.

## Goal

WEGA 3.1 is finished: restored byte-identically in the structure of 178 and released by 180. Its branch `wega31` goes to master as one commit with the
tag `v3.1-wega`; the quirks of the originals leave `host/KNOWLEDGE.md` and become issues of ZEUS-WEGA. Then ZEUS 3.21 begins (200).

## Done when

- PLZ carries a tag on the commit of the submodule.
- The squashed merge of the branch `wega31` is on master, tagged `v3.1-wega`; the branch stays for the whole history.
- Every row of the two quirk tables of `host/KNOWLEDGE.md` is an issue; the references in `src`, `compare`, `host` name the issues.

## Read first

- `178-final-structure.md` (the structure, the decisions about the repository and the history, what WEGA gives up when ZEUS starts); `180-release.md`.

## Decisions

- 2026-12-20 (owner): the work is done on the branch `wega31`; it goes to master as a squashed merge, where `v3.1-wega` is set; the branch stays for the whole
  history.
- 2026-12-22 (owner): the target branch is `master`. PLZ is tagged `v3.1-wega` by Claude (the owner pushes the tag); the release uses that
  version. The last release build before the tag; the owner sets the tag and makes the release on GitHub with the artifacts of `build/out/wega`.

## Steps

1. [x] The submodule PLZ (`host/PLZ`) tagged first (owner 2026-12-21): a tag in the repository PLZ (proposal: `v3.1-wega`) on the commit the
   submodule points to (`git submodule status`); the owner pushes it. The submodule pins that commit already; the tag keeps it from being lost (a
   rewritten branch of PLZ) and names the state of PLZ that belongs to 3.1.
   Done 2026-12-22: the annotated tag `v3.1-wega` on 81145c9f in host/PLZ (on origin/master of PLZ; local, the owner pushes it:
   `git -C host/PLZ push origin v3.1-wega`). `release.sh` stops when host/PLZ is not the commit the repository pins or has changes, and
   copies PLZ into the build tree from that commit (`git archive`), not from its working tree.
2. [x] Squashed merge to master, tag `v3.1-wega` (the owner). The release on GitHub: the ZIPs and SHA256SUMS of `build/out/wega`
   (`make -C host release`, last run 2026-12-22). Done (owner): master = one commit without parents, the tree of wega31 (`git commit-tree`),
   tagged `v3.1-wega`; wega31 then got master as a second parent (`git merge -s ours --allow-unrelated-histories`, no file changed),
   so that GitHub sees the two as related; the release `v3.1-wega` on GitHub with the 10 ZIPs and SHA256SUMS. The work goes on in the
   branch `zeus321`, made from master.
3. [x] (taken forward and done 2026-12-21: #1 to #567, by host/tools/quirkissues.py and quirkrefs.py, both deleted afterwards and in the history; the references turned in 178 step 7b, the tables of
   KNOWLEDGE.md deleted) The quirks as GitHub issues (owner 2026-12-20), the last step before increment 200 (ZEUS 3.21): every row of the two tables of `host/KNOWLEDGE.md`,
   "Bugs and quirks of the originals" and "Quirks fixed in the shipped build" (counted 2026-12-20: about 470 and 570 table lines, the same quirk can stand in
   both), becomes one issue of the repository ZEUS-WEGA, made with `gh` (the owner installs it; Claude writes them). Then the rows are deleted from
   KNOWLEDGE.md. From then on what is found new, and what more is learned about a known quirk, goes into the issues; for ZEUS 3.3 the issues are fixed.
   - Labels (proposal): `kept` / `fixed-in-shipped` (how the build handles it), `wega`, `zeus`, `both` (whom it concerns), the program (`prog:cas` ...),
     the kind (`bug`, `quirk`, `dead-code`, `undefined`).
   - One issue per quirk: the rows of both tables that describe the same quirk become one issue.
   - The references: about 260 places of `src`, `compare` and `host` name KNOWLEDGE.md (code comments, corpora: "a quirk of the original"); a table
     row -> issue number is kept, and the references are turned to the issue numbers.
   - The rules of CLAUDE.md (the quirks table kept current) and HOWTO_reconstruct.md are changed to the issues.
   - The issues go to the new repository itself (owner 2026-12-20). Before the first one is made the owner confirms its visibility (the issues are public
     when the repository is).

After this increment: increment 200, ZEUS 3.21 byte-identically (with `old/`), tag `v3.21`, then `old/` removed, more packages to `src/common`, the bugs
fixed (each on the owner's word, from the table "Bugs and quirks of the originals"), ZEUS 3.3 and WEGA 3.3.

## Not part of it

- ZEUS 3.21 itself.
