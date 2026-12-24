#include "game/save_dialog_task_funcs.h"

extern "C" {
typedef struct S1 S1;
struct S1;

struct S1 {
    char pad0[0x690];
    unsigned char locked;
};

extern char g_Pad[];
extern int Pad_SetEnabled(void *, int, int);

extern int SaveDialogTask_End(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    int new_var;
    int new_var2;
    int new_var3;
    new_var3 = 0x1;
    new_var = 0x0 ^ 0;
    p0->locked = 0;
    new_var2 = Pad_SetEnabled(&g_Pad, new_var3, new_var);
    int r0 = new_var2;
    return r0;
}
}
