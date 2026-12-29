/* C replacements for the assembler code of FreeCOM: cb_catch.asm, dummies.asm, lowexec.asm,
   termhook.asm, and for the CRITER module (shell/module.c) */

#include "../config.h"

#include <dos.h>
#include <stdlib.h>

#include "../include/command.h"
#include "../include/kswap.h"
#include "../include/module.h"

/* ^C while FreeCOM is active: only remember it, FreeCOM polls the counter */
int CBreakCounter = 0;
int cbreak_handler(void)
{
	++CBreakCounter;
	return 0;
}

/* ^C while an external program is active: end that program */
int child_cbreak_handler(void) { return 1; }

/* always fail */
int dummy_criter_handler(void) { return 3; }

/* there is no swapping, so only the address of the context matters */
kswap_p modContext(void)
{
	static kswap_t context;

	return &context;
}

/* run a program and wait for it; returns 0 or a DOS error code */
struct ExecBlock;
int lowLevelExec(char *cmd, struct ExecBlock *bl)
{
	struct dosregs r = { .ax = 0x4b00, .dx = (uintptr_t)cmd, .bx = (uintptr_t)bl };

	int_call(0x21, &r);
	return r.flags & CARRY ? (int)(r.ax & 0xffff) : 0;
}

/* fill an FCB with the first filename in cmdline; returns the rest, NULL if it is invalid */
struct fcb;
char *parsfnm(const char *cmdline, struct fcb *fcbptr, int option)
{
	struct dosregs r = { .ax = 0x2900 | (option & 0xff), .si = (uintptr_t)cmdline,
			     .di = (uintptr_t)fcbptr };

	int_call(0x21, &r);
	return (r.ax & 0xff) == 0xff ? NULL : (char *)r.si;
}
