/* issue #502: an initializer behind a syntax error */
static extern a = 3;
int ,b = 4;
int c = 5;
asm("nop");
