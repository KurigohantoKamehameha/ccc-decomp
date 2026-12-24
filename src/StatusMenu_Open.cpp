#include "game/funcs.h"

struct T {
    char b[0xFC0];
};

struct P2 {
    int a, b;
};
extern "C" struct T *g_StatusMenu;
extern "C" struct P2 g_StatusMenuText;
extern "C" void StatusMenu_Ctor(struct T *);

extern "C" bool StatusMenu_Open(void)
{
    if (!g_StatusMenu) {
        g_StatusMenuText.a = 0;
        g_StatusMenuText.b = 0;
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xFC0);
        if (p) {
            StatusMenu_Ctor(p);
            r = p;
        }
        g_StatusMenu = r;
    }
    return g_StatusMenu != 0;
}
