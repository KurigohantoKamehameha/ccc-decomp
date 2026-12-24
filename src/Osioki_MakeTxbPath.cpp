#include "game/osioki.h"

extern "C" char g_OsiokiTxbPath[];
extern "C" char s_sos_s_txb[];
extern "C" char s_interface_osioki[];
extern "C" int Osioki_GetCharaCode(Osioki *, int);
extern "C" int memset(void *, int, int);
extern "C" int sprintf(void *, void *, void *, int);

extern "C" void *Osioki_MakeTxbPath(Osioki *osioki, int arg1)
{
    int result = Osioki_GetCharaCode(osioki, osioki->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_OsiokiTxbPath), 0, 0x40);
    sprintf((&g_OsiokiTxbPath), (&s_sos_s_txb), (&s_interface_osioki), result);
    return (&g_OsiokiTxbPath);
}
