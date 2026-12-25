/* exp_int.h - private symbols common to both expect program and library

Written by: Don Libes, libes@cme.nist.gov, NIST, 12/3/90

Design and implementation of this program was paid for by U.S. tax
dollars.  Therefore it is public domain.  However, the author and NIST
would appreciate credit if this program or parts of it are used.
*/

#ifndef _EXPECT_INT_H
#define _EXPECT_INT_H

#ifndef TRUE
#define FALSE 0
#define TRUE 1
#endif

#ifndef HAVE_MEMCPY
#define memcpy(x,y,len) bcopy(y,x,len)
#endif

#include <limits.h>
#include <errno.h>

#if (TCL_MAJOR_VERSION < 8) || (TCL_MAJOR_VERSION == 8 && TCL_MINOR_VERSION < 6)
#error "Expect requires Tcl 8.6 or later"
#endif

/* Check, if Tcl version supports Tcl_Size,
   which was introduced in Tcl 9.
*/
#ifndef TCL_SIZE_MAX
    #define TCL_SIZE_MAX INT_MAX

    #ifndef Tcl_Size
        typedef int Tcl_Size;
    #endif

    #define TCL_SIZE_MODIFIER ""
    #define Tcl_GetSizeIntFromObj Tcl_GetIntFromObj
#endif

void	exp_console_set     (void);
void	expDiagLogPtrSet    (void (*)(const char *));
void	expDiagLogPtr       (char *);
void	expDiagLogPtrX      (char *,int);
void	expDiagLogPtrStr    (char *,char *);
void	expDiagLogPtrStrStr (char *,char *,char *);
void	expErrnoMsgSet      (const char * (*) (int));
const char *expErrnoMsg     (int);
const char *expCook         (const char *s, Tcl_Size *len);

int	expListGetElements  (Tcl_Interp *interp, Tcl_Obj *objPtr,
			        int *objcPtr, Tcl_Obj ***objvPtr);

/*
 * Tcl 9 enables strict profiles on channel by default. Channel data that
 * is not encoded as per the configured channel encoding will raise an error.
 * To avoid this, Expect sets the profile to "replace" which will replace
 * invalid encoded bytes with an encoding specific replacement character
 * U+FFFD for Unicode encodings. If you want the tcl8 profile instead,
 * change EXP_CHAN_PROFILE below. This is NOT recommended as it treats
 * invalid bytes as CP1252 which really means silently corrupt my data.
 */
#ifndef EXP_CHAN_PROFILE
#define EXP_CHAN_PROFILE "replace"
#endif
#if TCL_MAJOR_VERSION > 8
#define expSetChannelProfile(interp_, chan_) \
    Tcl_SetChannelOption((interp_), (chan_), "-profile", EXP_CHAN_PROFILE)
#else
#define expSetChannelProfile(interp_, chan_) TCL_OK
#endif

#ifdef NO_STDLIB_H
#  include "../compat/stdlib.h"
#else
#  include <stdlib.h>		/* for malloc */
#endif /*NO_STDLIB_H*/

#endif /* _EXPECT_INT_H */
