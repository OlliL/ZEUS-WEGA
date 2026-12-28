/*
 * optim.c (host): the port of src/common/cmd/cc/mip/optim.c for cparse (optim1.c) and codgen (optim3.c); codgen's own
 * parts under PASS3 (mfile3), as there.
 */
static char sccsid2[] __attribute__((unused)) = "@(#)optim\t1.2  8/28/84 - Zilog Inc";

# define SWAP(p,q) {sp=p; p=q; q=sp;}
# define RCON(p) (p->in.right->in.op==ICON)
# define RO(p) p->in.right->in.op
# define RV(p) p->in.right->tn.lval
# define LCON(p) (p->in.left->in.op==ICON)
# define LO(p) p->in.left->in.op
# define LV(p) p->in.left->tn.lval

# ifndef PASS3
NODE *fortarg(NODE *p)
{
	/* fortran function arguments */

	if( p->in.op == CM ){
		p->in.left = fortarg( p->in.left );
		p->in.right = fortarg( p->in.right );
		return(p);
		}

	while( ISPTR(p->in.type) ){
		p = buildtree( UNARY MUL, p, NIL );
		}
	return( optim(p) );
	}
# endif

NODE *optim(NODE *p)
{
	/* local optimizations, most of which are probably machine independent */

	int o, ty;
	register NODE *a;
	register NODE *b;
	int i __attribute__((unused));	/* (host: codgen does not use i and t) */
	NODE *sp;
	TWORD t __attribute__((unused));

# ifndef PASS3
	if( (t=BTYPE(p->in.type))==ENUMTY || t==MOETY ) econvert(p);
# endif
	ty = optype( o=p->in.op);
	if( ty == LTYPE ) return(p);

# ifdef PASS3
	/* the conversions that change nothing go */
	if( ty == BITYPE && RO(p) == SCONV ){
		p = rmconv( p, 'r' );
		ty = optype( o=p->in.op );
		}
	if( LO(p) == SCONV ){
		p = rmconv( p, 'l' );
		ty = optype( o=p->in.op );
		}
	if( p->in.op == SCONV ){
		p = rmconv( p, 'p' );
		ty = optype( o=p->in.op );
		}
# endif
	if( ty == BITYPE ) p->in.right = optim(p->in.right);
	p->in.left = optim(p->in.left);

	/* collect constants */

	switch(o){

# ifdef PASS3
	case UNARY AND:
		if( LO(p) != NAME ) cerror( "& error" );
		LO(p) = ICON;
	setuleft:
		p->in.left->in.type = p->in.type;
		p->in.op = FREE;
		return( p->in.left );
# else
	case SCONV:
	case PCONV:
		return( clocal(p) );

	case FORTCALL:
		p->in.right = fortarg( p->in.right );
		break;
# endif

	case UNARY MUL:
		if( LO(p) != ICON ) break;
# ifdef PASS3
		LO(p) = NAME;
		goto setuleft;
# else
		if( p->in.left->sn.rsym == NONAME ) break;	/* a fixed address, *(int *)0x4002: no symbol to name */
		LO(p) = NAME;

		/* paint over the type of the left hand side with the type of the top */
		p->in.left->in.type = p->in.type;
		p->in.left->fn.cdim = p->fn.cdim;
		p->in.left->fn.csiz = p->fn.csiz;
		p->in.op = FREE;
		return( p->in.left );
# endif

	case MINUS:
		/* WEGA: (x+a)-(x+b) is a-b, (x-a)-(x-b) is b-a, x-x is 0 */
		if( LO(p) == PLUS && RO(p) == PLUS && treeeq( p->in.left->in.left, p->in.right->in.left ) &&
				p->in.left->in.right->in.type == p->in.type && p->in.right->in.right->in.type == p->in.type ){
			a = (NODE *) tcopy( p->in.left->in.right );
			b = (NODE *) tcopy( p->in.right->in.right );
			goto rebuild;
			}
		goto minus1;
	minus2:
		if( RO(p) == MINUS && treeeq( p->in.left->in.left, p->in.right->in.left ) &&
				p->in.left->in.right->in.type == p->in.type && p->in.right->in.right->in.type == p->in.type ){
			b = (NODE *) tcopy( p->in.left->in.right );
			a = (NODE *) tcopy( p->in.right->in.right );
		rebuild:
			tfree( p->in.left );
			tfree( p->in.right );
			p->in.left = a;
			p->in.right = b;
# ifndef PASS3
			p = clocal( p );
# endif
		minus1:
			if( LO(p) == MINUS ) goto minus2;
			}
		if( treeeq( p->in.left, p->in.right ) && p->in.type != FLOAT && p->in.type != DOUBLE ){
			tfree( p->in.left );
			tfree( p->in.right );
			p->in.op = ICON;
# ifdef PASS3
			p->in.sname = 0;
			p->tn.rval = NONAME;
			p->tn.lval = 0;
			return( p );
# else
			p->sn.rsym = NONAME;
			p->tn.lval = 0;
			p = clocal( p );
			break;
# endif
			}
		if( !nncon(p->in.right) ) break;
		RV(p) = -RV(p);
		o = p->in.op = PLUS;

	/* fall through */
	case MUL:
	case PLUS:
	case AND:
	case OR:
	case ER:
		/* commutative ops; for now, just collect constants */
		/* someday, do it right */
		if( (nncon(p->in.left) && ( !ISPTR(p->in.left->in.type) || LO(p) != ICON )) ||
				( LCON(p) && !RCON(p) && !( RO(p) == REG && p->in.right->tn.rval == 15 ) &&
				!ISPTR(p->in.type) ) ) SWAP( p->in.left, p->in.right );
		if( (o == MINUS || o == PLUS) && nncon(p->in.right) && RV(p) == 0 ) goto zapright;
		/* make ops tower to the left, not the right */
		if( RO(p) == o && !ISPTR(p->in.type) && !ISPTR(p->in.right->in.left->in.type) ){
			NODE *t1, *t2, *t3;
			t1 = p->in.left;
			sp = p->in.right;
			t2 = sp->in.left;
			t3 = sp->in.right;
			/* now, put together again */
			p->in.left = sp;
			sp->in.left = t1;
			sp->in.right = t2;
			p->in.right = t3;
			}
		if(o == PLUS && LO(p) == MINUS && RCON(p) && RCON(p->in.left) &&
		  conval(p->in.right, MINUS, p->in.left->in.right)){
			zapleft:
			RO(p->in.left) = FREE;
			LO(p) = FREE;
			p->in.left = p->in.left->in.left;
			}
		if( RCON(p) && LO(p)==o && RCON(p->in.left) && conval( p->in.right, o, p->in.left->in.right ) ) goto zapleft;
		if( ISPTR(p->in.type) && LCON(p) && RO(p) == o && RCON(p->in.right) && conval( p->in.left, o, p->in.right->in.right ) ){
			p->in.right->in.right->in.op = FREE;
			RO(p) = FREE;
			p->in.right = p->in.right->in.left;
# ifdef PASS3
		neg:
			/* change +'s of negative consts back to - */
			if( o==PLUS && nncon(p->in.right) && RV(p)<0 ){
				RV(p) = -RV(p);
				p->in.op = MINUS;
				o = MINUS;
				}
			break;
# endif
			}
# ifdef PASS3
		if( LCON(p) && RCON(p) && conval( p->in.left, o, p->in.right ) ){
		zapright:
			RO(p) = FREE;
			goto setuleft;
			}
		goto neg;
# else
		else if( LCON(p) && RCON(p) && conval( p->in.left, o, p->in.right ) ){
		zapright:
			RO(p) = FREE;
			p->in.left = makety( p->in.left, p->in.type, p->fn.cdim, p->fn.csiz );
			p->in.op = FREE;
			return( clocal( p->in.left ) );
			}

		/* change muls to shifts */

		if( o==MUL && nncon(p->in.right) && (i=ispow2(RV(p)))>=0){
			if( i == 0 ){ /* multiplication by 1 */
				goto zapright;
				}
			o = LS;
			p->in.right->in.type = p->in.right->fn.csiz = INT;
			RV(p) = i;
			p->in.op = FREE;
			p = buildtree( LS, p->in.left, p->in.right );
			}

		/* change +'s of negative consts back to - */
		if( o==PLUS && nncon(p->in.right) && RV(p)<0 ){
			RV(p) = -RV(p);
			o = p->in.op = MINUS;
			}
		break;
# endif

	case DIV:
# ifndef PASS3
		if( nncon( p->in.right ) && p->in.right->tn.lval == 1 ) goto zapright;
# endif
	/* fall through */
	case ASG DIV:
	case MOD:
	case ASG MOD:	/* WEGA: unsigned by a power of 2 as a shift or an and */
		a = p->in.right;
		if( ISUNSIGNED(p->in.type) && nncon(a) && ispow2(a->tn.lval) > 0 ){
			if( o == MOD || o == ASG MOD ){
				p->in.op = (o == ASG MOD) ? ASG AND : AND;
				a->tn.lval--;
# ifndef PASS3
				if( p->in.left->in.type != p->in.type )
					p->in.left = makety( p->in.left, p->in.type, p->fn.cdim, p->fn.csiz );
# endif
				a->in.type = p->in.left->in.type;
				}
			else {
				p->in.op = (o == ASG DIV) ? ASG RS : RS;
				a->tn.lval = ispow2( a->tn.lval );
# ifndef PASS3
				if( p->in.op == RS && p->in.left->in.type != p->in.type )
					p->in.left = makety( p->in.left, p->in.type, p->fn.cdim, p->fn.csiz );
# endif
				}
			}
		break;

	case ASG PLUS:
	case ASG MINUS:
		if( nncon(p->in.right) && RV(p) == 0 ) goto zapright;
		break;

	case EQ:
	case NE:
	case LT:
	case LE:
	case GT:
	case GE:
	case ULT:
	case ULE:
	case UGT:
	case UGE:
		if( !LCON(p) ) break;

		/* exchange operands */

		sp = p->in.left;
		p->in.left = p->in.right;
		p->in.right = sp;
		p->in.op = revrel[p->in.op - EQ ];
# ifdef PASS3
		/* two constants: the value of the relation */
		if( !RCON(p) ) break;
		if( !conval( p->in.left, p->in.op, p->in.right ) ) break;
		sp = p->in.left;
		tfree( p->in.right );
		*p = *sp;
		tfree( sp );
# endif
		break;

		}

	return(p);
	}


int conval(NODE *p, int o, NODE *q)
{
	/* apply the op o to the lval part of p; if binary, rhs is val */
	int i, u;
	CONSZ val;

	val = q->tn.lval;
	u = ISUNSIGNED(p->in.type) || ISUNSIGNED(q->in.type);
	if( !nncon(p) && !nncon(q) ) return(0);
	if( !nncon(q) && o!=PLUS ) return(0);
	if( !nncon(p) && o!=PLUS && o!=MINUS ) return(0);

	/* two numbers: what both become (an int that is too big keeps its value, as the long it may be assigned to) */
	if( nncon(p) && nncon(q) && !ISPTR(p->in.type) && !ISPTR(q->in.type) ){
		if( p->in.type != q->in.type && o != LS && o != RS ){
			if( p->in.type == ULONG || q->in.type == ULONG ) p->in.type = ULONG;
			else if( p->in.type == LONG || q->in.type == LONG ) p->in.type = LONG;
			else p->in.type = u ? UNSIGNED : INT;
# ifndef PASS3
			p->fn.csiz = p->in.type;	/* sizeof looks here */
# endif
			}
		if( p->in.type == UNSIGNED ){
			if( p->tn.lval < 0 ) p->tn.lval &= 0xffffL;
			if( val < 0 ) val &= 0xffffL;
			}
		}
	u = p->in.type == ULONG;
	if( (u || p->in.type == UNSIGNED || ISPTR(p->in.type) || ISPTR(q->in.type)) && (o==LE||o==LT||o==GE||o==GT)) o += (UGE-GE);

	switch( o ){

	case PLUS:
#ifdef SEG
		if( ISPTR(p->in.type) ){
# ifdef PASS3
			/* ZEUS 3.21: with a name the whole sum */
			if( p->in.sname ) p->tn.lval = (CONSZ)((uint32_t)p->tn.lval + (uint32_t)val);
			else p->tn.lval = (CONSZ)((uint32_t)(val & 0xffff) + (uint32_t)p->tn.lval) & 0x7f00ffffL;
# else
			if( p->sn.rsym ) p->tn.lval = (CONSZ)((uint32_t)p->tn.lval + (uint32_t)val);
			else p->tn.lval = (CONSZ)((uint32_t)p->tn.lval + (uint32_t)(uint16_t)val) & 0x7f00ffffL;
# endif
			}
		else
#endif
			{
			p->tn.lval = (CONSZ)((uint32_t)p->tn.lval + (uint32_t)val);	/* host: wraps as the Z8000 */
			if( nncon(p) && (ISPTR(q->in.type) || !nncon(q)) ){	/* a number + an address */
				p->in.type = q->in.type;
# ifdef PASS3
				p->in.sname = q->in.sname ? q->in.sname : p->in.sname;
# else
				p->fn.cdim = q->fn.cdim;
				p->fn.csiz = q->fn.csiz;
				p->sn.rsym = q->sn.rsym;
# endif
				}
			}
		break;
	case MINUS:
#ifdef SEG
		if( ISPTR(p->in.type) ) p->tn.lval = (CONSZ)(((uint32_t)p->tn.lval - (uint32_t)val) & 0xffffL) | (ISPTR(q->in.type) ? 0L : p->tn.lval & 0x7f000000L);
		else
#endif
		p->tn.lval = (CONSZ)((uint32_t)p->tn.lval - (uint32_t)val);
		break;
	case MUL:
		p->tn.lval = (CONSZ)((uint32_t)p->tn.lval * (uint32_t)val);
		break;
	case DIV:
		if( val == 0 ) uerror( "division by 0" );
		else if( u ) p->tn.lval = (CONSZ)((uint32_t)p->tn.lval / (uint32_t)val);
		else if( val == -1 ) p->tn.lval = (CONSZ)(0 - (uint32_t)p->tn.lval);
		else p->tn.lval /= val;
		break;
	case MOD:
		if( val == 0 ) uerror( "division by 0" );
		else if( u ) p->tn.lval = (CONSZ)((uint32_t)p->tn.lval % (uint32_t)val);
		else p->tn.lval = val == -1 ? 0 : p->tn.lval % val;
		break;
	case AND:
		p->tn.lval &= val;
		break;
	case OR:
		p->tn.lval |= val;
		break;
	case ER:
		p->tn.lval ^=  val;
		break;
	case LS:
		i = val;
		p->tn.lval = (CONSZ)((uint32_t)p->tn.lval << i);	/* host: a negative value shifted as the Z8000 */
		break;
	case RS:
		i = val;
		if( u ) p->tn.lval = (CONSZ)((uint32_t)p->tn.lval >> i);
		else p->tn.lval >>= i;
		break;

	case UNARY MINUS:
		p->tn.lval = (CONSZ)(0u - (uint32_t)p->tn.lval);	/* host: wraps as the Z8000 */
		break;
	case COMPL:
		p->tn.lval = ~p->tn.lval;
		break;
	case NOT:
		p->tn.lval = !p->tn.lval;
		goto rel;
	case EQ:
		p->tn.lval = p->tn.lval == val;
		goto rel;
	case NE:
		p->tn.lval = p->tn.lval != val;
		goto rel;
	case LT:
		p->tn.lval = p->tn.lval < val;
		goto rel;
	case LE:
		p->tn.lval = p->tn.lval <= val;
		goto rel;
	case GT:
		p->tn.lval = p->tn.lval > val;
		goto rel;
	case GE:
		p->tn.lval = p->tn.lval >= val;
		goto rel;
	case ULT:
		p->tn.lval = (uint32_t)p->tn.lval < (uint32_t)val;
		goto rel;
	case ULE:
		p->tn.lval = (uint32_t)p->tn.lval <= (uint32_t)val;
		goto rel;
	case UGT:
		p->tn.lval = (uint32_t)p->tn.lval > (uint32_t)val;
		goto rel;
	case UGE:
		p->tn.lval = (uint32_t)p->tn.lval >= (uint32_t)val;
		goto rel;
	rel:
		p->in.type = INT;	/* also of two longs */
# ifndef PASS3
		p->fn.csiz = INT;
# endif
		break;
	default:
		return(0);
		}
	if( p->in.type == UNSIGNED && p->tn.lval < 0 ) p->tn.lval &= 0xffffL;
	return(1);
	}

int treeeq(NODE *p, NODE *q)
{ /* are the trees p and q equal */
	int o;

	if( (o = p->in.op) != q->in.op ) return( 0 );
	switch( optype(o) ){

	case LTYPE:
# ifdef PASS3
		if( o == NAME || o == ICON ) return( p->in.sname == q->in.sname && p->tn.lval == q->tn.lval );
		return( p->tn.lval == q->tn.lval && p->tn.rval == q->tn.rval );
# else
		return( p->tn.lval == q->tn.lval && p->sn.rsym == q->sn.rsym );
# endif

	case BITYPE:
		if( !treeeq( p->in.right, q->in.right ) ) return( 0 );
		/* fall through */
	case UTYPE:
		return( treeeq( p->in.left, q->in.left ) );
		}
	return( 0 );
	}

NODE *rmconv(NODE *p, char c)
{ /* drop a conversion that changes nothing: c 'r' of the right side, 'l' of the left side, else of p */
	register NODE *q, *r;

	if( c == 'r' ){
		q = p->in.right;
		if( q->in.type == q->in.left->in.type || ( bsize( q->in.type ) == bsize( q->in.left->in.type ) &&
				!( notflt( q->in.type ) ^ notflt( q->in.left->in.type ) ) ) ||
				( q->in.type == DOUBLE && q->in.left->in.type == FLOAT ) ){
			r = (NODE *) tcopy( q->in.left );
			tfree( q );
			p->in.right = r;
			}
		}
	else if( c == 'l' ){
		q = p->in.left;
		if( q->in.type == q->in.left->in.type || ( bsize( q->in.type ) == bsize( q->in.left->in.type ) &&
				!( notflt( q->in.type ) ^ notflt( q->in.left->in.type ) ) ) ||
				( q->in.type == DOUBLE && q->in.left->in.type == FLOAT ) ){
			r = (NODE *) tcopy( q->in.left );
			tfree( q );
			p->in.left = r;
			}
		}
	else if( p->in.type == UNDEF ){
		r = (NODE *) tcopy( p->in.left );
		tfree( p );
		p = r;
		}
	return( p );
	}

int notflt(TWORD t)
{ /* is t not a floating type */
	return( t == FLOAT || t == DOUBLE ? 0 : 1 );
	}
