#include "game/chara_pack_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char s_pack_chara_pack_s_1d[1];
extern char s_pack_chara_pack_s[1];

void CharaPack_RequestByName(int param_1, int param_2, int param_3)
{
    unsigned char auStack_110[256];
    memset(auStack_110, 0, 0xff);
    if (!(param_3 == (-1))) {
        sprintf((char *)auStack_110, s_pack_chara_pack_s_1d, (param_2 * 5) + 0x8b64458, *((unsigned int *)(param_1 + 0x88)));
    } else {
        sprintf((char *)auStack_110, s_pack_chara_pack_s, ((*((int *)(param_1 + 0x7c))) * 5) + 0x8b64458);
    }
    *((int *)(param_1 + 0x7c)) = param_2;
    *((unsigned char *)(param_1 + 0xaf)) = 1;
    CharaPack_Request((CharaPackInfo *)param_1);
    *((unsigned int *)(param_1 + 0x70)) = 2;
    return;
}
}
