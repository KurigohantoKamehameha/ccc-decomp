extern "C" {
#include "game/save.h"
extern void *g_Sound;
void func_088077D4(void);
void func_08912FF4(void *, unsigned char);
void func_08913094(void *, unsigned char);
inline void SetA(void *s, int v) { func_08912FF4(s, v); }
inline void SetB(void *s, unsigned char v) { func_08913094(s, v); }
void func_0890B758(bool);
void func_088071C8(void)
{
    g_GameState.flags = 0;
    if (g_Save.f5C & 4) {
        g_Save.f5C &= ~4;
        func_088077D4();
        g_GameState.f8 = 0x47;
    } else if (2 & g_Save.f5C) {
        g_GameState.f8 = g_Save.f30;
        g_GameState.f10 = g_Save.f34;
    } else
        g_GameState.f8 = g_Save.f64;
    g_GameState.fC = -1;
    SetA(g_Sound, (unsigned char)g_Save.config.f48);
    SetB(g_Sound, g_Save.config.f4C);
    if (g_Save.f5C & 1)
        g_GameState.flags |= 0x800;
    g_Save.f5C &= ~3;
    func_0890B758(g_Save.config.f58 != 0);
}
}
