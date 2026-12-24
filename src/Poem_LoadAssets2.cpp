#include "game/poem_task.h"

extern "C" {
struct P2 {
    int a, b;
};
extern struct P2 g_PoemPos;
extern char D_089BD5F0[1], D_089BD60C[1], D_089BD628[1], D_089BD648[1], D_089BD5D8[1], D_089BD5C8[1];
void *LayoutRes_Load(char *, int, int);
void *ResTable_Add(char *, int);
int TexBank_Load(char *, int, int);
void PoemTask_SetState(void *, char *, int);
void *File_Load(char *, int, void *, int, void *, int);
void EffectSystem_AddPack(void *, int, int);
int EffectSystem_IsOpen(void);
void EffectSystem_Open(void);

void Poem_LoadAssets2(PoemTask *poemTask)
{
    if (poemTask->step == 0) {
        g_PoemPos.a = 0;
        g_PoemPos.b = 0;
        if (!LayoutRes_Load(D_089BD5F0, 0x410, 1) || !ResTable_Add(D_089BD60C, 0x41A) ||
            !TexBank_Load(D_089BD628, 399, 0)) {
            PoemTask_SetState(poemTask->state, D_089BD5D8, 0);
        } else {
            poemTask->effectPack = (int)File_Load(D_089BD648, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((void *)poemTask->effectPack, 1, 0);
            if (!EffectSystem_IsOpen()) {
                EffectSystem_Open();
                poemTask->ownsEffects = 1;
            }
            PoemTask_SetState(poemTask->state, D_089BD5C8, 0);
        }
    }
}
}
