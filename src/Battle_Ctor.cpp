#include "game/battle.h"

extern "C" {
struct Row { int a[4]; int b[4]; };
extern Row g_BattleCameraPresets[1];
extern void *Battle_vtable[1];
void List_Init(Battle *, void *);
void *BattleSide_Ctor(void *);
void __vec_new(void *, int, int, void *(*)(void *));
void Battle_Init(Battle *, int);
int CharaParam_GetId(int);
Battle *Battle_Ctor(Battle *s, int arg)
{
    List_Init(s, 0);
    *(void **)((char *)s + 0x44) = Battle_vtable;
    s->f48 = 1;
    s->f4C = 0; s->fC0 = 0; s->fC4 = 0; s->fC8 = 0;
    s->f50 = -1;
    s->flags = 0;
    for (int i = 0; i < 4; i++) {
        s->slotIds[i] = -1; s->f68[i] = -1; s->fCC[i] = 0; s->f88[i] = -1; s->f98[i] = 1; s->fA8[i] = -1; s->f78[i] = 0;
    }
    s->fB8 = 0x82;
    s->fBC = 0; s->fDC = 0; s->script = 0; s->fE4 = 0; s->turn = 0; s->fF0 = 0;
    __vec_new(s->side, 2, 0x10C, BattleSide_Ctor);
    s->f31C = -1; s->track = -1; s->f328 = 0; s->f32C = 0; s->f340 = 0; s->f344 = 0; s->f348 = 0; s->f34C = 0; s->f350 = 0; s->f354 = 0;
    s->f358 = 0; s->f359 = 1; s->f35C = 0; s->camera = 0; s->f364 = -1; s->f368 = -1; s->f36C = 0; s->f370 = 0; s->f374 = -1; s->f378 = 0; s->f37C = 0; s->f380 = -1; s->f384 = 0;
    s->f3C0 = 0; s->f3B4 = 0; s->f3B0 = 0; s->f3AC = 0; s->f3BC = -1; s->f3B8 = -1; s->f3C4 = 0; s->f3C8 = 0; s->f3CC = 0; s->f3D0 = 0; s->hud = 0;
    s->trackPending = 0; s->f424 = 0; s->f428 = 0; s->f42C = 0; s->f430 = 0; s->f434 = 0; s->f438 = 0; s->f43C = 0; s->f440 = 0; s->f444 = 0; s->f448 = 0;
    s->f44C = 0.0f; s->f450 = 0.0f;
    Battle_Init(s, arg);
    s->fE4 = 1;
    bool set;
    if (s->f50 == -1) {
        set = 0;
        for (int j = 0; j < 4; j++) {
            if (j == 0) {
                if (s->slotIds[j] == 0x14) {
                    switch (s->fA8[j]) { case 2: s->f78[j] = 1; break; case 4: s->f78[j] = 2; break; case 3: s->f78[j] = 3; break; }
                } else {
                    switch (s->fA8[j]) { case 1: s->f78[j] = 1; break; case 2: s->f78[j] = 2; break; case 3: s->f78[j] = 4; break; case 4: s->f78[j] = 3; break; }
                }
            }
            int v = -1; if (s->f68[j] != -1) v = CharaParam_GetId(s->f68[j] + s->f78[j]); s->slotIds[j] = v;
        }
    } else set = 1;
    if (set) {
        for (int k = 0; k < 4; k++) {
            int id = g_BattleCameraPresets[s->f50].a[k];
            s->f68[k] = id;
            if (id != -1) {
                s->slotIds[k] = CharaParam_GetId(id);
                s->f88[k] = g_BattleCameraPresets[s->f50].b[k];
            }
        }
    }
    return s;
}
}
