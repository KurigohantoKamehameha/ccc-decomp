#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tutorial.h"
#include "game/tutorial_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/tutorial_globals.h"
#include "game/pak_funcs.h"

extern "C" {

extern const char s_interface_tutorial_tutorial_s_txb[1];

int Tutorial_LoadAssets(Tutorial *self)
{
    char path[256];
    if (Pak_PendingCount() == 0) {
        sprintf(path, s_interface_tutorial_tutorial_s_txb, g_TutorialNames[self->tutorialId]);
        TexBank_Load(path, 0x13A, 0);
        self->pageCount = (int)PackFile_GetCount((ObjFilePack *)(TexBank_Get(0x13A)->file));
        LoadScreen_SetMode(0);
        return 1;
    }
    return 0;
}
}
