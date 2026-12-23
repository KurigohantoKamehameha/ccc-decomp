#include "game/save.h"
typedef struct A { int f0; int f4; char data[0x30]; } A;
typedef struct B { int f0; float f4; float f8; int fC; int f10; int f14; int f18; float f1C; float f20; } B;
typedef struct C { int f0; int f4; float f8; float fC; int f10; } C;

typedef struct Bk {
    int b0; float b4; float b8; int bC; int b10; int b14; int b18; float b1C; float b20;
    int c0; int c4; float c8; float cC; int c10;
    int g34; int g38; int g3C; int g40;
} Bk;
extern Bk g_SavedFieldState;
extern A g_SavedScreenFilter;
A *ScreenFilter_Get(void);
B *BgField_GetWave(void);
C *BgField_GetFog(void);
void *memcpy(void *, const void *, unsigned int);
void FieldScreen_SaveOrRestore(unsigned char restore)
{
    A *a = ScreenFilter_Get();
    B *b = BgField_GetWave();
    C *c = BgField_GetFog();
    if (!restore) {
        g_SavedFieldState.b0 = b->f0;
        g_SavedFieldState.b4 = b->f4;
        g_SavedFieldState.b8 = b->f8;
        g_SavedFieldState.bC = b->fC;
        g_SavedFieldState.b10 = b->f10;
        g_SavedFieldState.b14 = b->f14;
        g_SavedFieldState.b1C = b->f1C;
        g_SavedFieldState.b20 = b->f20;
        g_SavedFieldState.c0 = c->f0;
        g_SavedFieldState.c4 = c->f4;
        g_SavedFieldState.c8 = c->f8;
        g_SavedFieldState.cC = c->fC;
        g_SavedFieldState.c10 = c->f10;
        g_SavedFieldState.g34 = g_GameState.ev[0];
        g_SavedFieldState.g38 = g_GameState.ev[1];
        g_SavedFieldState.g3C = g_GameState.ev[2];
        g_SavedFieldState.g40 = g_GameState.ev[3];
        g_SavedScreenFilter.f0 = a->f0;
        g_SavedScreenFilter.f4 = a->f4;
        memcpy(g_SavedScreenFilter.data, a->data, sizeof(a->data));
    } else {
        a->f0 = g_SavedScreenFilter.f0;
        a->f4 = g_SavedScreenFilter.f4;
        b->f0 = g_SavedFieldState.b0;
        b->f4 = g_SavedFieldState.b4;
        b->f8 = g_SavedFieldState.b8;
        b->fC = g_SavedFieldState.bC;
        b->f10 = g_SavedFieldState.b10;
        b->f14 = g_SavedFieldState.b14;
        b->f1C = g_SavedFieldState.b1C;
        b->f20 = g_SavedFieldState.b20;
        c->f0 = g_SavedFieldState.c0;
        c->f4 = g_SavedFieldState.c4;
        c->f8 = g_SavedFieldState.c8;
        c->fC = g_SavedFieldState.cC;
        c->f10 = g_SavedFieldState.c10;
        g_GameState.ev[0] = g_SavedFieldState.g34;
        g_GameState.ev[1] = g_SavedFieldState.g38;
        g_GameState.ev[2] = g_SavedFieldState.g3C;
        g_GameState.ev[3] = g_SavedFieldState.g40;
    }
}
