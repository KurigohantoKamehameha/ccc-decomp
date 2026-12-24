#include "game/tutorial.h"
#include "game/tutorial_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
typedef struct Bank
{
    char pad[12];
    void *data;
} Bank;

extern int Pak_PendingCount(void);
extern const char *g_TutorialNames[1];
extern const char s_interface_tutorial_tutorial_s_txb[1];
extern void TexBank_Load(char *, int, void *);
extern Bank *TexBank_Get(int);

int Tutorial_LoadAssets(Tutorial *self)
{
    char path[256];
    if (Pak_PendingCount() == 0) {
        sprintf(path, s_interface_tutorial_tutorial_s_txb, g_TutorialNames[self->tutorialId]);
        TexBank_Load(path, 0x13A, 0);
        self->pageCount = (int)PackFile_GetCount((ObjFilePack *)(TexBank_Get(0x13A)->data));
        LoadScreen_SetMode(0);
        return 1;
    }
    return 0;
}
}
