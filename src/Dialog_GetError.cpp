#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/dialog_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

extern "C++" {
struct Obj1 {
    int a;
};

struct Obj2 {
    int a;
};

inline Obj1 *Mgr()
{
    return (Obj1 *)g_SystemDialog;
}

inline Obj2 *Cur()
{
    return (Obj2 *)InstallNotice_Get();
}
}

int Dialog_GetError(void)
{
    int p;
    if (Binder_Get()->usesNotice == 0) {
        p = (int)Mgr();
        if (!p)
            return 0;
        p = SystemDialog_IsBusy((SystemDialog *)p);
    } else {
        p = (int)Cur();
        if (!p)
            return 0;
        p = InstallNotice_IsOpen((InstallNotice *)p);
    }
    return p;
}
}
