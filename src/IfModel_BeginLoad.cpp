#include "game/funcs.h"
#include "game/if_model.h"

extern "C" {
extern const char *g_IfModelNames[1];
extern const char s_pack_s[1];
void LoadScreen_SetMode(int);
int sprintf(char *, const char *, ...);

void IfModel_BeginLoad(IfModel *menu, int index)
{
    char path[256];
    menu->state = 0;
    menu->modelId = index;
    LoadScreen_SetMode(0);
    sprintf(path, s_pack_s, g_IfModelNames[index]);
    Pak_Request(path, 0, -1, 0, 0);
}
}
