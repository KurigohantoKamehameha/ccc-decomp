#include "game/osioki.h"

extern "C" {
extern char g_OsiokiPakPath[64];
extern const char s_pack_osioki_s[1], s_pack_osioki_s_pak[1];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern const char *Osioki_GetCharaCode(Osioki *, int);

char *Osioki_MakePakPath(Osioki *osioki, int unused, unsigned char alternate)
{
    const char *name = Osioki_GetCharaCode(osioki, osioki->charaId);
    char *buf;
    if (!name)
        return 0;
    buf = g_OsiokiPakPath;
    memset(buf, 0, 64);
    if (alternate == 0)
        sprintf(buf, s_pack_osioki_s, name);
    else
        sprintf(buf, s_pack_osioki_s_pak, name);
    return buf;
}
}
