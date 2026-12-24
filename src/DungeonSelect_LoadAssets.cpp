#include "game/dungeon_select.h"

extern "C" {
extern char D_089BC8DC[1], D_089BC904[1], D_089BC92C[1], D_089BC954[1], D_089BC980[1], D_089BC788[1],
    DungeonSelect_UpdateIntro_method[1];
extern void *g_Sound;

int LayoutRes_Load(char *path, int id, int mode);
int ResTable_Add(char *path, int id);
int TexBank_Load(char *path, int id, int mode);
int LayoutRes_CenterScripts(int id);
void Sound_LoadBank(void *s, int id);
void DungeonSelect_SetState(void *msg, char *text, int a);
void DungeonSelect_SetPhase(void *msg, int a);
void *File_Load(char *path, int a, unsigned int *size, int b, int c, int d);

void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        if (LayoutRes_Load(D_089BC8DC, 0x42E, 1) == 0 || LayoutRes_Load(D_089BC904, 0x42F, 1) == 0 ||
            ResTable_Add(D_089BC92C, 0x42E) == 0 || TexBank_Load(D_089BC954, 0x26C, 0) == 0) {
            DungeonSelect_SetState(dungeonSelect->state, D_089BC788, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x42E) != 0 && LayoutRes_CenterScripts(0x42F) != 0) {
            Sound_LoadBank(g_Sound, 0xA);
            DungeonSelect_SetPhase(dungeonSelect->state, 1);
            break;
        }
        DungeonSelect_SetState(dungeonSelect->state, D_089BC788, 0);
        return;
    case 1: {
        unsigned int size = 0;
        void *p;
        p = dungeonSelect->data = File_Load(D_089BC980, 0, &size, -1, 0, 0);
        if (p != 0) {
            dungeonSelect->entries = p;
            dungeonSelect->entryCount = size / 0x90;
            DungeonSelect_SetState(dungeonSelect->state, DungeonSelect_UpdateIntro_method, 0);
        } else {
            DungeonSelect_SetState(dungeonSelect->state, D_089BC788, 0);
        }
        break;
    }
    }
}
}
