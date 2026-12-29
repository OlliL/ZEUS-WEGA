/* The tables of icptab.c */
struct config {
	char	*c_name;	/* the letter of the option -c */
	char	*c_desc;
	int	c_type;		/* ICP_A to ICP_P */
};
struct proto {
	char	*p_name;	/* the file of the protocol has it, too */
	char	p_id;		/* PROTOA to PROTOO */
};
extern struct config config[];
extern struct proto proto[];
extern int nconfig, nproto;
