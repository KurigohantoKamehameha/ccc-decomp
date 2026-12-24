#include "game/sg_chara_funcs.h"
#include "game/libc_funcs.h"

extern "C" char g_SgCharaTxbPath[];
extern "C" char s_fmt_s_s_s_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_txb[];
extern "C" int Sg_GetCharaCode();

void *SgChara_MakeTxbPath(Sg *sg, int arg1)
{
    int result = Sg_GetCharaCode();
    if (result == 0) {
        return 0;
    }
    memset((&g_SgCharaTxbPath), 0, 0x80);
    sprintf((char *)(&g_SgCharaTxbPath), (const char *)(&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), result, (&s_txb));
    return (&g_SgCharaTxbPath);
}
