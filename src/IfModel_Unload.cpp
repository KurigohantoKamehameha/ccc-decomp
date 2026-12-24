#include "game/if_model.h"

extern "C" {
extern char *g_IfModelNames[1];
extern char s_pack_s_pak[1];
void LayoutRes_Unload(int);
void TexBank_Free(int);
void ResTable_Remove(int);
void Mob_Delete(int);
int sprintf(char *, const char *, ...);
void Pak_Release(char *);

void IfModel_Unload(struct IfModel *model)
{
    char buf[256];
    LayoutRes_Unload(0x44);
    TexBank_Free(0x10C);
    ResTable_Remove(0x1C);
    if (model->mob)
        Mob_Delete(model->mob);
    sprintf(buf, s_pack_s_pak, g_IfModelNames[model->modelId]);
    Pak_Release(buf);
}
}
