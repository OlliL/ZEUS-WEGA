# common/etc: the files of /etc of both systems (increment 178; the configuration of the P8000 is in ../../wega/etc) (and the .cshrc of the root directory: dot.cshrc) that no program owns (configuration of the system: passwd, group, inittab, rc, profile, ...), as they
# are in the WEGA root. The commands of /etc are in ../cmd (scripts as NAME.sh, as in System III).
#
#   make install PREFIX=dir    copy them below dir/etc with the modes of the originals
#
# The network (4.0; increment 400): hosts, networks, protocols, services (these two of 2.11BSD), ftpusers, inetd.conf, netstart (called by rc_csh).
#
# The list empty (mode, name): the files that are empty on the installation tape of ZEUS 3.21; made only where there are none.
# A line of profile, cshprofile, rc, inittab, passwd, dot.cshrc that begins with @WEGA@ or @ZEUS@ belongs to that system only (TZ: WEGA MEZ-1MES,
# ZEUS PST8PDT; root's name and password, the getty of tty3, the mount of rc); install keeps the lines of VARIANT (increment 178).

SHELL = /bin/sh

PREFIX = /
VARIANT = wega

all:

install:
	sh ../../mkdirs.sh $(PREFIX)/etc
	cp checklist $(PREFIX)/etc/checklist ; chmod 644 $(PREFIX)/etc/checklist
	sh sys.sh $(VARIANT) < cshprofile > $(PREFIX)/etc/cshprofile ; chmod 644 $(PREFIX)/etc/cshprofile
	cp group $(PREFIX)/etc/group ; chmod 644 $(PREFIX)/etc/group
	sh sys.sh $(VARIANT) < inittab > $(PREFIX)/etc/inittab ; chmod 664 $(PREFIX)/etc/inittab
	sh sys.sh $(VARIANT) < passwd > $(PREFIX)/etc/passwd ; chmod 644 $(PREFIX)/etc/passwd
	sh sys.sh $(VARIANT) < profile > $(PREFIX)/etc/profile ; chmod 644 $(PREFIX)/etc/profile
	sh sys.sh $(VARIANT) < rc > $(PREFIX)/etc/rc ; chmod 744 $(PREFIX)/etc/rc
	cp termcap.others $(PREFIX)/etc/termcap.others ; chmod 644 $(PREFIX)/etc/termcap.others
	cp rc_csh $(PREFIX)/etc/rc_csh ; chmod 744 $(PREFIX)/etc/rc_csh
	sh sys.sh $(VARIANT) < dot.cshrc > $(PREFIX)/.cshrc ; chmod 640 $(PREFIX)/.cshrc
	for f in hosts networks protocols services ; do cp $$f $(PREFIX)/etc/$$f ; chmod 644 $(PREFIX)/etc/$$f ; done
	sh sys.sh $(VARIANT) < ftpusers > $(PREFIX)/etc/ftpusers ; chmod 644 $(PREFIX)/etc/ftpusers
	sh sys.sh $(VARIANT) < inetd.conf > $(PREFIX)/etc/inetd.conf ; chmod 644 $(PREFIX)/etc/inetd.conf
	sh sys.sh $(VARIANT) < netstart > $(PREFIX)/etc/netstart ; chmod 744 $(PREFIX)/etc/netstart
	sh ../../mkdirs.sh $(PREFIX)/z/net
	sh sys.sh $(VARIANT) < netinst > $(PREFIX)/z/net/netinst ; chmod 755 $(PREFIX)/z/net/netinst
	sh ../../mkdirs.sh $(PREFIX)/usr/adm $(PREFIX)/usr/lib
	while read m f ; do \
		if [ ! -f $(PREFIX)/$$f ] ; then cp /dev/null $(PREFIX)/$$f ; chmod $$m $(PREFIX)/$$f ; fi ; \
	done < empty

# the directories of the WEGA root with their modes (the list dirs), the last step of make install (src/Makefile): the other Makefiles make the
# directories their files need (../../mkdirs.sh, with the mode of the umask), the empty ones (usr/spool/queuer/requestdir, ...) only exist here
dirs::
	sh sys.sh $(VARIANT) < dirs | while read m d ; do case $$m in \#*) ;; *) sh ../../mkdirs.sh $(PREFIX)/$$d ;; esac ; done
	sh sys.sh $(VARIANT) < dirs | while read m d ; do case $$m in \#*) ;; *) chmod $$m $(PREFIX)/$$d ;; esac ; done

clean:

.PHONY: all install dirs clean
