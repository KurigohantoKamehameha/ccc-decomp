#include "game/sg_chara_funcs.h"
#include "game/libc_funcs.h"

extern "C" char g_SgCharaText2Path[];
extern "C" char s_s_s_s_text2_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_bin_2[];
extern "C" int Sg_GetCharaCode();

void *SgChara_MakeText2Path(Sg *sg, int arg1)
{
    int result = Sg_GetCharaCode();
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaText2Path), 0, 0x80);
    sprintf((char *)(&g_SgCharaText2Path), (const char *)(&s_s_s_s_text2_s), (&s_interface_sg_2), (&s_sg), result, (&s_bin_2));
    return (&g_SgCharaText2Path);
}
