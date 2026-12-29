/*
 * advbss.c - the common data of lib/adventure in the order of the original of ZEUS 3.21 (the name is a guess; as exbss.c of ex). Linked first,
 * it gives the order of the commons (the linker allocates them in the order of their first mention); no code, no data. Each is
 * declared by its size only (hdr.h defines the variables, an #include would give its order); its declaration there is the comment.
 * Compiled without -H: the order is that of the PLZ assembler (-H) but for holdng, saved, knfloc and gaveup (owner 2026-12-24).
 */
int	snake;
int	abbnum;
int	daltlc;
int	attack;
int	tally2;
int	hintlc[20];
int	closng;
int	newloc;
int	holdng;
int	cond[141];	/* int cond[LOCSIZ] */
int	wd1;	/* char *wd1 */
int	food;
int	maxtrs;
int	wd2;	/* char *wd2 */
int	spk;
int	lamp;
int	plant2;
int	delhit;
int	tablet;
int	troll2;
int	panic;
int	fixed[101];
int	plac[101];
int	hinted[20];
int	dloc[7];
int	water;
int	troll;
int	limit;
int	savet;
int	pyram;
int	iwest;
int	plant;
int	rug;
int	hntmax;
int	SHORT;
int	grate;
int	saved;
int	maxdie;
int	messag;
int	latncy;
int	numdie;
int	actspk[35];
int	verb;
int	prop[101];
int	yea;
int	kq;
int	k;
int	knfloc;
int	oil;
int	chloc2;
int	clock1;
int	bear;
int	say;
int	detail;
int	emrald;
int	dragon;
int	dflag;
int	back;
int	place[101];
int	chasm;
int	chloc;
int	clam;
int	tridnt;
int	pearl;
int	odloc[7];
int	mirror;
int	mxscor;
int	atloc[141];	/* int atloc[LOCSIZ] */
int	stick;
int	link[201];
int	dkill;
int	keys;
int	turns;
int	chest;
int	throw;
int	k2;
int	clock2;
int	clsses;
int	scorng;
int	pillow;
int	wzdark;
int	abb[141];	/* int abb[LOCSIZ] */
int	vend;
int	bird;
int	null;
int	tk[21];
int	find;
int	obj;
int	fixd[101];
int	oldlc2;
int	spices;
int	closed;
int	cage;
int	lmwarn;
int	invent;
int	knife;
int	cave;
int	fissur;
int	vase;
int	bonus;
int	dseen[7];
char	ctext[72];	/* struct text ctext[CLSMAX] */
int	steps;
char	ltext[846];	/* struct text ltext[LOCSIZ] */
char	ptext[606];	/* struct text ptext[101] */
char	stext[846];	/* struct text stext[LOCSIZ] */
char	mtext[210];	/* struct text mtext[MAGSIZ] */
char	rtext[1230];	/* struct text rtext[RTXSIZ] */
int	oldloc;
int	rod2;
int	bottle;
int	entrnc;
int	cval[12];	/* int cval[CLSMAX] */
int	door;
int	loc;
int	rod;
int	tkk;	/* struct travlist *tkk */
char	voc[2048];	/* struct hashtab voc[HTSIZE] */
int	foobar;
int	batter;
int	chain;
int	magzin;
int	nugget;
int	travel[141];	/* struct travlist *travel[LOCSIZ] */
int	eggs;
int	dprssn;
int	dwarf;
int	lock;
int	tally;
int	dtotal;
int	hints[100];	/* int hints[20][5] */
int	oyster;
int	look;
int	demo;
int	coins;
int	axe;
int	gaveup;
