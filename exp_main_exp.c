/* main.c - main() and some logging routines for expect

Written by: Don Libes, NIST, 2/6/90

Design and implementation of this program was paid for by U.S. tax
dollars.  Therefore it is public domain.  However, the author and NIST
would appreciate credit if this program or parts of it are used.
*/

/* Don't use stubs since we are in the main application. */
#undef USE_TCL_STUBS

#include "expect_cf.h"
#include <stdio.h>
#include "tcl.h"
#include "expect.h"
#include "exp_int.h"
#include "expect_tcl.h"
#include <stdlib.h>

#if TCL_MAJOR_VERSION > 8
/*
 * For Tcl 9 and later, all open 
*/
static const char *exp_post_init_script =
	"rename ::open _exp_tcl_open\n"
	"proc ::open {args} {\n"
	"    set chan [_exp_tcl_open {*}$args]\n"
	"    catch {fconfigure $chan -profile " EXP_CHAN_PROFILE "}\n"
	"    return $chan\n"
	"}\n";
#endif

int
main(int argc, char *argv[])
{
	int rc = 0;
	char buffer [30];
#if TCL_MAJOR_VERSION > 8
	Tcl_Channel chan;
	int i;
	int stdTypes[] = {TCL_STDIN, TCL_STDOUT, TCL_STDERR};
	const char *stdNames[] = {"stdin", "stdout", "stderr"};
#endif

	Tcl_Interp *interp = Tcl_CreateInterp();
	Tcl_FindExecutable(argv[0]);

	if (Tcl_Init(interp) == TCL_ERROR) {
	    fprintf(stderr,"Tcl_Init failed: %s\n",Tcl_GetStringResult (interp));
	    (void) exit(1);
	}

	if (Expect_Init(interp) == TCL_ERROR) {
	    fprintf(stderr,"Expect_Init failed: %s\n",Tcl_GetStringResult (interp));
	    (void) exit(1);
	}

#if TCL_MAJOR_VERSION > 8
	/*
	 * Set standard channels to use the replace profile so we do not
	 * error out on mismatched encodings.
	 */
	for (i = 0; i < (sizeof(stdTypes) / sizeof(stdTypes[0])); ++i) {
		chan = Tcl_GetStdChannel(stdTypes[i]);
		/* Ignore profile errors and keep going. */
		if (chan != NULL) {
			if (expSetChannelProfile(interp, chan) != TCL_OK) {
				fprintf(stderr, "Expect init warning: failed to set profile on channel %s: %s\n", stdNames[i], Tcl_GetStringResult(interp));
			}
		}
	}
	if (Tcl_Eval(interp, exp_post_init_script) != TCL_OK) {
		fprintf(stderr, "Expect init warning: %s\n", Tcl_GetStringResult(interp));
	}
	Tcl_ResetResult(interp);
#endif
	exp_parse_argv(interp, argc, argv);

	/* become interactive if requested or "nothing to do" */
	if (exp_interactive)
		(void) exp_interpreter(interp,(Tcl_Obj *)0);
	else if (exp_cmdfile)
		rc = exp_interpret_cmdfile(interp,exp_cmdfile);
	else if (exp_cmdfilename)
		rc = exp_interpret_cmdfilename(interp,exp_cmdfilename);

	/* assert(exp_cmdlinecmds != 0) */

	/* SF #439042 -- Allow overide of "exit" by user / script
	 */

	sprintf(buffer, "exit %d", rc);
	Tcl_Eval(interp, buffer); 
	/*NOTREACHED*/
	return 0;		/* Needed only to prevent compiler warning. */
}

