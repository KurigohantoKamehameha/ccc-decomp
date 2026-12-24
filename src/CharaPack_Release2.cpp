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
    char pad90[0x1E];
    unsigned char busy;
};

extern "C" {
extern const char s_pack_chara_pack_s_1d_pak[1], s_pack_chara_pack_s_1d_1d_pak[1], s_pack_chara_pack_s_d_pak[1],
    s_pack_chara_pack_s_pak[1], s_pack_chara_pack_s_d_pak_2[1];
extern const char s_pack_chara_pack_ner_2_pak[1], s_pack_chara_pack_emi_2_pak[1], s_pack_chara_pack_emi_3_pak[1],
    s_pack_chara_pack_tam_2_pak[1], s_pack_chara_pack_tam_3_pak[1], s_pack_chara_pack_rin_2_pak[1],
    s_pack_chara_pack_gil_2_pak[1], s_pack_chara_pack_gaw_2_pak[1], s_pack_chara_pack_rob_2_pak[1];

void CharaPack_Release2(CharaPackEntry *charaPackEntry)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((Entry *)charaPackEntry)->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->id);
        if (((Entry *)charaPackEntry)->kind == 0 || ((Entry *)charaPackEntry)->kind == 1) {
            if (((Entry *)charaPackEntry)->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->id, ((Entry *)charaPackEntry)->sub);
        }
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ROBIN) {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
    } else if (((Entry *)charaPackEntry)->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
    }
    Pak_ReleaseByName((int)name);
    Pak_Release((int)name);
    if (strlen(extra) != 0) {
        Pak_ReleaseByName((int)extra);
        Pak_Release((int)extra);
    }
}
}
