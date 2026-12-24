/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): visetyscale.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/ultraerror.h"
#include "PR/ultralog.h"
#include "PRinternal/viint.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* visetyscale.c */
void osViSetYScale(f32 value) {
    register u32 saveMask;

#ifdef _DEBUG
    if (!__osViDevMgr.active) {
        __osError(ERR_OSVISETYSCALE_VIMGR, 0);
        return;
    }

    if ((value < 0.05f) || (value > 1.0f)) {
        __osError(ERR_OSVISETYSCALE_VALUE, 1, OS_LOG_FLOAT(value));

        if (value < 0.05f) {
            value = 0.05f;
        } else {
            value = 1.0f;
        }
    }
#endif

    saveMask = __osDisableInt();

    __osViNext->y.factor = value;
    __osViNext->state |= VI_STATE_YSCALE_UPDATED;
    __osRestoreInt(saveMask);
}
