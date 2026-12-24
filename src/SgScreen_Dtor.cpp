#include "game/part_id.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/sg_asset_funcs.h"
#include "game/sg_screen_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" {
extern const PartId D_089B9460[8];
extern const PartId D_089B92E0[4];
extern const char *g_SgPakExt;

static inline void ReleasePak(const char *name)
{
    char path[256];
    memset(path, 0, sizeof(path));
    unsigned int length = strlen(name);
    memcpy(path, name, length);
    char *end = path + length;
    const char *extension = g_SgPakExt;
    memcpy(end, extension, strlen(extension));
    Pak_Release((int)(path));
}

void SgScreen_Dtor(void *screen, int flags)
{
    if (!screen)
        return;
    SgAsset_Release((SgAsset *)screen);
    for (int i = 11; i >= 0; --i) {
        TexBank_Free(0x259 + i);
    }
    for (int i = 7; i >= 0; --i) {
        ReleasePak(D_089B9460[i].name);
    }
    for (int i = 3; i >= 0; --i) {
        ReleasePak(D_089B92E0[i].name);
    }
    if (flags & 1)
        Mem_Free(screen);
}
}
