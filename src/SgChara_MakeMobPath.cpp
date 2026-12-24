#include "game/sg_chara_funcs.h"
#include "game/libc_funcs.h"

extern "C" char g_SgCharaMobPath[];
extern "C" char s_s_smot_s_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_mob[];
extern "C" int Sg_GetCharaCode();

void *SgChara_MakeMobPath(Sg *sg, int arg1)
{
    int result = Sg_GetCharaCode();
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaMobPath), 0, 0x80);
    sprintf((char *)(&g_SgCharaMobPath), (const char *)(&s_s_smot_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_mob));
    return (&g_SgCharaMobPath);
}
