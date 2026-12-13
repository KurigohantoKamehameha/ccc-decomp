#include "game/save.h"
#include "game/funcs.h"

extern void func_08804934(int, int, int);
extern int func_08823C58(void *, int);
extern int func_08823EF8(int);
extern int func_08806764(int);

void func_088064D0(int profile)
{
    if (profile == -1) {
        g_Save.f8 = 13;
    } else {
        g_Save.f8 = profile != 0;
    }
    Var_Set(0x62, g_Save.f8);
    if (g_Save.f8 == 0) {
        func_08804934(0x1D, 0, 1);
        func_08804934(0x1E, 0, 0);
    } else if (g_Save.f8 == 1) {
        func_08804934(0x1D, 0, 0);
        func_08804934(0x1E, 0, 1);
    }
    int language = 0;
    if (profile != -1) {
        language = profile;
    }
    g_Save.lang = language;
    int paramIndex = func_08823EF8(g_Save.f8);
    func_08823C58(&g_Save.fCC4, paramIndex);
    if (g_Save.fCCE != -1) {
        func_08804934(g_Save.fCCE, g_Save.fCD0, 1);
    }
    if (g_Save.fCD2 != -1) {
        func_08804934(g_Save.fCD2, g_Save.fCD4, 1);
    }
    g_Save.fCE0 = func_08806764(1);
}
