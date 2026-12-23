#include "game/funcs.h"
#include "game/protos.h"
struct Arr1 {
    int count;
    struct E1 { int f0; } **data;
};
struct Arr2 {
    int count;
    struct E2 { int f0; void *f4; } **data;
};
extern struct Arr1 D_08B6CA20;
extern struct Arr2 D_08B6CA28;
extern void *g_Sound;
extern void *D_08A2B540;
extern unsigned char D_08A2B544;
void EffectSystem_RemovePack(void *);
void Field_ReleaseLevelData(void) {
    if (D_08B6CA20.count > 0 && D_08B6CA20.data) {
        int i;
        for (i = 0; i < D_08B6CA20.count; i++) {
            if (D_08B6CA20.data[i]) {
                if (D_08B6CA20.data[i]->f0 >= 0) {
                    Sound_FreeBank(g_Sound, D_08B6CA20.data[i]->f0);
                }
                if (D_08B6CA20.data[i]) {
                    Mem_Free(D_08B6CA20.data[i]);
                    D_08B6CA20.data[i] = 0;
                }
                D_08B6CA20.data[i] = 0;
            }
        }
        if (D_08B6CA20.data) {
            Mem_FreeHeap3(D_08B6CA20.data);
            D_08B6CA20.data = 0;
        }
        D_08B6CA20.data = 0;
    }
    if (D_08B6CA28.count > 0 && D_08B6CA28.data) {
        int i;
        for (i = 0; i < D_08B6CA28.count; i++) {
            if (D_08B6CA28.data[i]) {
                if (D_08B6CA28.data[i]->f4) {
                    EffectSystem_RemovePack(D_08B6CA28.data[i]->f4);
                    File_Free(D_08B6CA28.data[i]->f4);
                    D_08B6CA28.data[i]->f4 = 0;
                }
                if (D_08B6CA28.data[i]) {
                    Mem_Free(D_08B6CA28.data[i]);
                    D_08B6CA28.data[i] = 0;
                }
                D_08B6CA28.data[i] = 0;
            }
        }
        if (D_08B6CA28.data) {
            Mem_FreeHeap3(D_08B6CA28.data);
            D_08B6CA28.data = 0;
        }
        D_08B6CA28.data = 0;
    }
    if (D_08A2B540) {
        File_Free(D_08A2B540);
        D_08A2B540 = 0;
    }
    D_08A2B544 = 0;
}
