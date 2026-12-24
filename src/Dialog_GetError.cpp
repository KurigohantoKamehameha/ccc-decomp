#include "game/binder.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void *g_SystemDialog;
Binder *Binder_Get(void);
int SystemDialog_IsBusy(void *);
void *InstallNotice_Get(void);
int InstallNotice_IsOpen(void *);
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
        p = SystemDialog_IsBusy((void *)p);
    } else {
        p = (int)Cur();
        if (!p)
            return 0;
        p = InstallNotice_IsOpen((void *)p);
    }
    return p;
}
}
