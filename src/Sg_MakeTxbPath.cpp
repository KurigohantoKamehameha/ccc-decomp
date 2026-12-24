#include "game/sg_funcs.h"
#include "game/libc_funcs.h"

struct S1 {
    char pad0[0x324];
    int charaId;
};

extern "C" char g_SgTxbPath[];
extern "C" char s_ssg_s_txb[];
extern "C" char s_interface_sg[];
extern "C" int Osioki_GetCharaCode(S1 *, int);

void *Sg_MakeTxbPath(Osioki *osioki, int arg1)
{
    S1 *sg = (S1 *)osioki;
    int result = Osioki_GetCharaCode(sg, sg->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgTxbPath), 0, 0x40);
    sprintf((char *)(&g_SgTxbPath), (const char *)(&s_ssg_s_txb), (&s_interface_sg), result);
    return (&g_SgTxbPath);
}
