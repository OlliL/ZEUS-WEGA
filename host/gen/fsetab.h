/* fsetab.h (host only): ../../src/wega/cmd/fse/fsetab.h for fsepar on the host: the struct parms in the layout of
   WEGA as bytes (an int 2, a long 4, big-endian, no padding: 206 bytes), the program file holds it so */
/*****************************************************/
/*                                                   */
/*       WEGA/VENIX/XENIX -Variante  Version 2.1     */
/*       - mit Kopierschutz                          */
/*       - Bildschirmansteuerung ueber Termcap       */
/*                                                   */
/*       Stand: 14.01.89                             */
/*                                                   */
/*****************************************************/



#ifndef byte
#define byte unsigned char
#endif


struct parms {
byte	mask[2];		/* 							*/
byte	incr[2];		/* 							*/
byte	_gotoXY[20];	/* 1,2,3,4,5,6,7                                        */
byte	_clrscr[10];	/* die Structur enthaelt 1-7 als erste Bytes		*/
byte	_clreol[10];	/* zur Kennung fuer fseinst				*/
byte	_delline[10];	/* fseinst traegt die Steuerzeichenfolgen		*/
byte	_insline[10];	/* entsprechend Termcap ein und verschluesselt die	*/
byte	_ins_ch[10];	/* gesamte Structur mit mask und incr (beide ^= 0xe5)	*/
byte	_video[10];
byte	_nvideo[10];
byte	_vmod[2];		/* (videomode) 0 fuer P8000, 1 bei VENIX 		*/
byte	clrwait[2];
byte	gotowait[2];
byte	inodepos[4];
byte	auslfrno[2];	/* - 2207 ergibt die wahre				*/
byte	cntrl[26];
byte	cntrl1[26];
byte	cntrl2[26];
byte	inode[2];
byte	bytemask[2];
byte	cntrmode[2];
byte	dmpascii[2];
byte	autotab[2];
byte	insert[2];
char	TERM[10];
};

