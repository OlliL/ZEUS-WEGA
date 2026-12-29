static char sccsid[] = "@[$]hyphen.c\t2.1  01/24/83 17:56:37 - Zilog Inc";
char b;
char c[512];
int j;		/* length of the word */
int nread = 1;
char buf[512];

main(argc,argv) int argc; char *argv[]; {
int l,isw,k,ifile,status;

status = 0;
if(--argc <= 0)
	{ifile = 0;
	argc = 0;
	goto newl;
	}

l = 1;
while(argc--)
	{printf("%s:\n \n",argv[l]);
	ifile = open(argv[l++],0);
	if(ifile < 0)
		{write(2,"cannot open input file\n",23);
		status = 1;
		continue;
		}
	newl:
	isw = j =  0;
	cont:
		while((b = get(ifile)) != 0)
			{if((b >= 'a' && b <= 'z') ||
			(b >= 'A' && b <= 'Z'))
				{put(b);
				goto cont;
				}
			if(b == '-')
			{put(b);
				if((b = get(ifile)) != '\n')
				{put(b);
				goto cont;
				}
				if(j == 1)goto newl;
				isw = 1;
				while(((b = get(ifile)) == ' ')
				|| (b == '\t') || (b == '\n'));
				put(b);
				goto cont;
				}
			if(b == '\n'){if(isw != 1)goto newl; }
			if(isw == 1)
				{k = 0;
				put('\n');
				while(k < j)putchar(c[k++]);
				}
			isw = j = 0;
			}
	if(ifile > 0)
		close(ifile);
	}
exit(status);
}

put(ch) char ch; {	/* what is too long for a word is cut */
	if(j < sizeof(c) - 1 || (ch == '\n' && j < sizeof(c)))
		c[j++] = ch;
}

get(ifile) int ifile;{
	static char *ibuf;

  if(--nread){
    return(*ibuf++);}

  if(nread = read(ifile,buf,512)){
      if(nread < 0)goto err;

    ibuf = buf;
    return(*ibuf++);
    }

  nread = 1;
  return(0);

err:
  nread = 1;
  printf("read error\n");
  return(0);

}
