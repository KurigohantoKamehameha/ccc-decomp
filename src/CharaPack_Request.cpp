#include "game/chara_pack_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/character_data.h"
#include "game/chara_ids.h"

struct Entry {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x21];
    unsigned char async;
};

extern "C" {
extern const char s_pack_chara_pack_s_1d[1], s_pack_chara_pack_s_1d_1d[1], s_pack_chara_pack_s_d[1],
    s_pack_chara_pack_s[1], s_pack_chara_pack_s_d_2[1], s_pack_chara_pack_ner_2[1], s_pack_chara_pack_emi_2[1],
    s_pack_chara_pack_emi_3[1], s_pack_chara_pack_tam_2[1], s_pack_chara_pack_tam_3[1], s_pack_chara_pack_rin_2[1],
    s_pack_chara_pack_gil_2[1], s_pack_chara_pack_gaw_2[1], s_pack_chara_pack_rob_2[1];

void CharaPack_Request(CharaPackInfo *charaPackInfo)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((Entry *)charaPackInfo)->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d, ((Entry *)charaPackInfo)->kind[g_CharaNames], ((Entry *)charaPackInfo)->id);
        if (((Entry *)charaPackInfo)->kind == 0 || ((Entry *)charaPackInfo)->kind == 1) {
            if (((Entry *)charaPackInfo)->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d, ((Entry *)charaPackInfo)->kind[g_CharaNames], ((Entry *)charaPackInfo)->id, ((Entry *)charaPackInfo)->sub);
        }
    } else if (((Entry *)charaPackInfo)->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3);
    } else if (((Entry *)charaPackInfo)->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2);
    } else if (((Entry *)charaPackInfo)->kind == CHARA_ROBIN) {
        if (((Entry *)charaPackInfo)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d, ((Entry *)charaPackInfo)->kind[g_CharaNames], ((Entry *)charaPackInfo)->sub);
        else
            sprintf(name, s_pack_chara_pack_s, ((Entry *)charaPackInfo)->kind[g_CharaNames]);
    } else {
        if (((Entry *)charaPackInfo)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_2, ((Entry *)charaPackInfo)->kind[g_CharaNames], ((Entry *)charaPackInfo)->sub);
        else
            sprintf(name, s_pack_chara_pack_s, ((Entry *)charaPackInfo)->kind[g_CharaNames]);
    }
    if (((Entry *)charaPackInfo)->kind == 1 || ((Entry *)charaPackInfo)->kind == 0 || ((Entry *)charaPackInfo)->kind == CHARA_SABER || ((Entry *)charaPackInfo)->kind == CHARA_ARCHER || ((Entry *)charaPackInfo)->kind == CHARA_CASTER || ((Entry *)charaPackInfo)->kind == CHARA_GILGAMESH)
        Pak_Request(name, 0, -1, 0, 0);
    else if (((Entry *)charaPackInfo)->async)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
}
