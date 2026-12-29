
# WEGA tool chain, Linux side. Everything in here runs on the Linux host:
#
#   z8k-emu/   emulator that runs the original WEGA binaries (the oracle)
#   tools/     analysis scripts (disassembler, object and archive readers)
#   cc/        the WEGA cc and scc drivers built for Linux (cross tools)
#   ar/        the WEGA ar built for Linux (cross tool)
#   pack/      the WEGA pack (Huffman file packer) built for Linux and macOS (gcc, clang)
#   binutils/  the WEGA ranlib, strip and size built for Linux (cross tools)
#   cc/popt/     the WEGA peephole optimizer built for Linux (cross tool)
#   cc/codgen/   the WEGA code generators codgen and scodgen built for Linux (cross tools)
#   cc/gopt/     the WEGA global optimizer gopt built for Linux (cross tool)
#   cc/cparse/   the WEGA front ends cparse and scparse built for Linux (cross tools)
#   cas/       the WEGA assembler cas built for Linux (cross tool)
#   ld/        the WEGA loaders ld, sld and gld built for Linux (cross tools)
#
# The WEGA programs themselves are built from ../src (make -C ../src/common/cmd);
# here they are built with the tools of the repository alone (tools/selfbuild.sh: the C99 tools of this
# directory, the old compilers under z8k-emu) and compared with the originals:
#
#   make checkall [NAME=n] [PATCH=file|ref]  everything that is byte-identical (a variant: increment 105), each program with its compiler, on a copy of the
#                        files in git, and the corpora (tools/checkall.sh): the check to run before a commit
#   make checkall-nocache  the same, the corpora without their store (now and then: checks the cache itself)
#   make wbin            the tools and the root of the build in SELF (tools/selfbuild.sh tools): SELF/hbin (all tools, for the PATH), SELF/boot
#   make oldroot         the old compilers and libraries from the sources, into SELF/oldroot (bin/ccvN, lib/vN/{cparse,codgen,popt}), and src/common/lib:
#                        stage1 lib stage2 of ../src/Makefile, in the working tree; then: z8k-emu -r OLDROOT /bin/ccv1 -c -O foo.c
#   make src             the same and ../src/common/cmd
#

# WEGA: the original WEGA 3.1 file tree (ROOT of the emulator); default: WEGA_ROOT of tools/paths.sh
WEGA := $(shell PATHS_MODE=print sh tools/paths.sh | sed -n 's/^WEGA_ROOT=//p')
# the complete root of WEGA of this host (tools/wegaroot.sh: macOS gets getty, GETTY, init, INIT)
WEGAABS = $(shell WEGA_ROOT=$(abspath $(WEGA)) sh tools/wegaroot.sh)
EMU  = $(abspath z8k-emu/z8k-emu)

# the tools and roots of the build, the old compilers in SELF/oldroot (not in git)
SELF = $(abspath ../tmp/self)
OLDROOTABS = $(SELF)/oldroot

# a command with the tools of the build in the PATH; the Makefiles of src use the plain names
RUNSELF = sh tools/selfbuild.sh run $(SELF)

all: cc popt codgen gopt cparse ar binutils cas ld cpp pack yacc lex plzdriver chkout lint1 gen

cc ar binutils cas ld pack yacc lex chkout lint1 gen:
	$(MAKE) -C $@ all

# lex and lint1 need yacc (parser.y, cgram.y)
lex: yacc
lint1: yacc

# the passes of the compiler: below cc/, as in src/common/cmd/cc (increment 155)
popt codgen gopt cparse cpp:
	$(MAKE) -C cc/$@ all

# the PLZ tools in C99 (the submodule PLZ, github.com/OlliL/PLZ): the host candidates of the corpora of as, plzsys and plzcg;
# built from its sources each time (a copy of the tree may bring objects along)
plz:
	$(MAKE) -C PLZ clean
	$(MAKE) -C PLZ all

# the driver plz and uimage (plzdriver/): the PLZ/SYS chain of WEGA on the passes of host/ and of the submodule PLZ (built without
# clean here: make all builds what is missing)
plzdriver:
	$(MAKE) -C PLZ all
	$(MAKE) -C plzdriver all

# the release 3.21 of WEGA and ZEUS (increments 180, 270): the install trees against release/expected-*.csv, the images; build/out/release
release:
	sh release/release.sh

# the update tape, the installation tape with the update and the disks of ZEUS 3.21 (increments 270, 292) from an install tree of the ZEUS build (install.zeus of checkall.sh -b):
# make -C host zeus-images TREE=/abs/install.zeus; build/out/zeus: .tap, .img (raw), .chd
zeus-images:
	sh release/zeus-images.sh "$(TREE)"

# the installation of ZEUS from that tape in MAME (host/mame/README.md; MAME_ZEUS), and the disk of zeus-images checked and booted; the comparison of the
# two disks is only a report (GEN-14)
ZTAP = ../build/out/zeus/zeus-3.21-update-install.tap
ZRAW = ../build/out/zeus/zeus-3.21.img
ZCHD = ../build/out/zeus/zeus-3.21.chd
zeus-images-test:
	python3 mame/zeus_install.py -w ../build/zeus/installtest $(ZTAP)
	python3 release/zeusdiskcmp.py $(ZRAW)
	-python3 release/zeusdiskcmp.py $(ZRAW) ../build/zeus/installtest/disk.chd
	python3 mame/zeus_boot.py -d $(ZCHD) -w ../build/zeus/boottest 'uname -a' 'df' 'sum /zeus'

# after make release, in MAME: the two disks of WEGA booted (multi-user, login, commands), the installation from the start disk and the
# floppies onto an empty disk (about 20 minutes), the package floppies on that disk; ZEUS: the installation from the tape, both disks booted
ZI = ../build/wega/images/zeus
release-test:
	python3 release/boottest.py ../build/wega/images/disk1/disk1.chd ../build/wega/boottest1
	python3 release/boottest.py ../build/wega/images/disk2/disk2.chd ../build/wega/boottest2
	python3 release/installtest.py ../build/wega/images ../build/wega/installtest
	python3 release/pkgtest.py ../build/wega/images ../build/wega/installtest/disk.chd ../build/wega/pkgtest
	$(MAKE) zeus-images-test ZTAP=$(ZI)/zeus-tape/zeus-3.21-update-install.tap ZRAW=$(ZI)/zeus-disk1/zeus-3.21.raw ZCHD=$(ZI)/zeus-disk1/zeus-3.21.chd
	python3 mame/zeus_boot.py -d $(ZI)/zeus-disk2/zeus-3.21-src.chd -w ../build/zeus/boottest2 'uname -a' 'df' 'ls /z/src'

# the native build of 3.21 under the emulator (increment 275): the make and sh of the install tree SYS=wega|zeus of the checkall NAME=n (it keeps
# its trees with CHECK_KEEP=1) build src and old as on the machine, twice; about an hour per system. Before a release and after larger changes of Makefiles.
nativebuild:
	i=install ; [ "$(SYS)" = zeus ] && i=install.zeus ; sh tools/nativebuild.sh "$(SYS)" /tmp/wega_check$(if $(NAME),.$(NAME))/$$i

# checkall: the build check (-b), the normal case; checkall-full WHY='...': with all corpora (which one when: HOWTO_reconstruct.md, chapter 8)
checkall:
	WEGA=$(WEGAABS) CHECK_NAME="$(NAME)" CHECK_PATCH="$(PATCH)" sh tools/checkall.sh -b

checkall-full:
	WEGA=$(WEGAABS) CHECK_NAME="$(NAME)" CHECK_PATCH="$(PATCH)" CHECK_FULL="$(WHY)" sh tools/checkall.sh

checkall-nocache:
	WEGA=$(WEGAABS) CHECK_NAME="$(NAME)" CHECK_PATCH="$(PATCH)" CORPUS_NOCACHE=1 CHECK_FULL="$(WHY)" sh tools/checkall.sh

# the host builds with the sanitizers of clang on their corpora (tools/sanitize.sh; PROGS=...: only these corpora)
sanitize:
	WEGA=$(WEGAABS) OLDROOT=$(OLDROOTABS) sh tools/sanitize.sh $(PROGS)

wbin:
	rm -rf $(SELF)/tree && mkdir -p $(SELF)/tree
	(cd .. && git ls-files -co --exclude-standard -- src old host | tar cf - -T -) | (cd $(SELF)/tree && tar xf -)
	sh tools/selfbuild.sh tools $(SELF) $(SELF)/tree $(EMU) > $(SELF)/tools.log 2>&1 || { tail -5 $(SELF)/tools.log; exit 1; }
	for t in $(SELF)/bin/*; do [ -e $(SELF)/hbin/$${t##*/} ] || ln -s $$t $(SELF)/hbin/; done

oldroot: wbin
	$(RUNSELF) $(MAKE) -C ../src MAKEARGS="-j8" stage1 OLDROOT=$(OLDROOTABS)
	sh tools/selfbuild.sh lib $(SELF) ..
	$(RUNSELF) $(MAKE) -C ../src MAKEARGS="-j8" stage2 OLDROOT=$(OLDROOTABS)

# host/LIBC_MEMBERS.md, host/LIBC_MEMBERS_ZEUS.md: checkall.sh -b with its build log, then the tables (recon/libc.py table)
libmembers:
	CHECK_KEEP=1 sh recon/oldcc.sh matrix log
	python3 recon/libc.py table

src: oldroot
	$(RUNSELF) $(MAKE) -C ../src MAKEARGS="-j8" cmds uts OLDROOT=$(OLDROOTABS)

clean:
	$(MAKE) -C cc clean
	$(MAKE) -C ar clean
	$(MAKE) -C pack clean
	$(MAKE) -C binutils clean
	$(MAKE) -C cc/popt clean
	$(MAKE) -C cc/codgen clean
	$(MAKE) -C cc/gopt clean
	$(MAKE) -C cc/cparse clean
	$(MAKE) -C cas clean
	$(MAKE) -C cc/cpp clean

.PHONY: nativebuild release zeus-images zeus-images-test plz plzdriver yacc lex chkout lint1 gen release-test libmembers all checkall checkall-full checkall-nocache sanitize wbin oldroot src clean cc popt codgen gopt cparse ar binutils cas ld cpp pack
