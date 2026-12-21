# common/etc: the files of /etc of both systems (increment 178; the configuration of the P8000 is in ../../wega/etc) (and the .cshrc of the root directory: dot.cshrc) that no program owns (configuration of the system: passwd, group, inittab, rc, profile, ...), as they
# are in the WEGA root. The commands of /etc are in ../cmd (scripts as NAME.sh, as in System III).
#
#   make install PREFIX=dir    copy them below dir/etc with the modes of the originals

SHELL = /bin/sh

PREFIX = /

all:

install:
	sh ../../mkdirs.sh $(PREFIX)/etc
	cp checklist $(PREFIX)/etc/checklist ; chmod 644 $(PREFIX)/etc/checklist
	cp cshprofile $(PREFIX)/etc/cshprofile ; chmod 644 $(PREFIX)/etc/cshprofile
	cp group $(PREFIX)/etc/group ; chmod 644 $(PREFIX)/etc/group
	cp inittab $(PREFIX)/etc/inittab ; chmod 664 $(PREFIX)/etc/inittab
	cp passwd $(PREFIX)/etc/passwd ; chmod 644 $(PREFIX)/etc/passwd
	cp profile $(PREFIX)/etc/profile ; chmod 644 $(PREFIX)/etc/profile
	cp rc $(PREFIX)/etc/rc ; chmod 744 $(PREFIX)/etc/rc
	cp rc_csh $(PREFIX)/etc/rc_csh ; chmod 744 $(PREFIX)/etc/rc_csh

# the directories of the WEGA root with their modes (the list dirs), the last step of make install (src/Makefile): the other Makefiles make the
# directories their files need (../../mkdirs.sh, with the mode of the umask), the empty ones (usr/spool/queuer/requestdir, ...) only exist here
dirs::
	while read m d ; do case $$m in \#*) ;; *) sh ../../mkdirs.sh $(PREFIX)/$$d ;; esac ; done < dirs
	while read m d ; do case $$m in \#*) ;; *) chmod $$m $(PREFIX)/$$d ;; esac ; done < dirs

clean:

.PHONY: all install dirs clean
