@WEGA@0,5,10,15,20,25,30,35,40,45,50,55 * * * * /usr/lib/atrun
@WEGA@0			 	  7 * * * /usr/bin/calendar -
@WEGA@0 			 	  7 * * * /bin/csh /etc/man.dbmgr
@ZEUS@0,5,10,15,20,25,30,35,40,45,50,55	*	*	*	*	/usr/lib/atrun
@ZEUS@20	1	*	*	*	/usr/bin/calendar -
@ZEUS@0 3 * * * /bin/csh /etc/man.dbmgr
