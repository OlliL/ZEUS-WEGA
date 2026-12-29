static char sccsid[] = "@[$]dounit.c\t1.1  09/13/83 13:39:24 - Zilog Inc";
#include "stdio.h"
#include "messages.h"
#include "lrnref"

dounit()
{
	char tbuff[100];

	if (todo == 0)
		return;
	wrong = 0;
retry:
	start(todo);
	sprintf(tbuff, "../../%s/L%s", sname, todo);	/* script = lesson */
	scrin = fopen(tbuff, "r");
	if (scrin == NULL) {
		fprintf(stderr, M_NOSCR);
		wrapup(1);
	}

	copy(0, scrin);
	if (more == 0)
		return;
	copy(1, stdin);
	if (more == 0)
		return;
	copy(0, scrin);

	if (comfile >= 0)
		close(comfile);
	wait(&didok);
	didok = (status == 0);
	if (!didok) {
		wrong++;
		printf(M_WRONG,
			wrong > 1 ? M_STILL : "");
		fflush(stdout);
		for(;;) {
			answer(tbuff);
			if (tbuff[0] == 'y') {
				printf(M_AGAIN);
				fflush(stdout);
				goto retry;
			} else if (strcmp(tbuff, "bye") == 0) {
				wrapup(1);
			} else if (tbuff[0] == 'n') {
				wrong = 0;
				printf(M_SKIP, todo);
				fflush(stdout);
				break;
			} else {
				printf(M_YESNO);
				fflush(stdout);
			}
		}
	}
	setdid(todo, sequence++);
}

