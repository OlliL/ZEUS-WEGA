
typedef union  {
	int32_t	l;
	int	i;
	char	*p;
	struct pst *pp;
	NODE	*np;
} YYSTYPE;
extern YYSTYPE yylval;
# define COMPL 1
# define DOT 4
# define PLUS 5
# define MINUS 6
# define DIV 10
# define MUL 11
# define SHL 12
# define SHR 13
# define AND 14
# define OR 15
# define XOR 16
# define LSEG 17
# define RSEG 18
# define BAR 19
# define COLON 20
# define DCOLON 21
# define HASH 22
# define AT 23
# define SSEG 24
# define OSEG 25
# define LBRACE 26
# define RBRACE 27
# define LPAR 28
# define RPAR 29
# define NL 30
# define COMMA 31
# define EQ 32
# define GASSIGN 33
# define LASSIGN 34
# define SYMBOL 37
# define COMM 38
# define EXTERN 39
# define EVEN 40
# define ODD 41
# define BYTE 42
# define WORD 43
# define LONG 44
# define BLKB 45
# define BLKW 46
# define BLKL 47
# define STABL 48
# define STABN 49
# define STABP 50
# define STABR 51
# define REG 52
# define REGPAIR 53
# define BREG 54
# define COND 55
# define NVI 56
# define OPCODE 57
# define FLAGS 59
# define CTLREG 60
# define REGQUAD 61
# define FPREG 62
# define TOK62 63
# define TOK63 64
# define TOK64 65
# define TOK65 66
# define TOK66 67
# define TOK67 68
# define TOK68 69
# define TOK69 70
# define TOK70 71
# define TOK71 72
# define TOK72 73
# define FPFLAG 74
# define FPMODE 75
# define CODE 76
# define DATA 77
# define BSS 78
# define SEG 79
# define NONSEG 80
# define JPR 81
# define CALLR 82
# define PSEC 83
# define ADDR 84
# define LINE 85
# define NUMBER 86
# define NEWNAME 87
# define NEWLOCAL 88
# define STRING 89
