union CharaPackEntry;
struct Entry {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x1E];
    unsigned char busy;
};

extern "C" {
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
unsigned strlen(const char *);
void Pak_ReleaseByName(char *);
void Pak_Release(char *);
extern char g_CharaNames[1][5];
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
    } else if (((Entry *)charaPackEntry)->kind == 0x18) {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
    } else if (((Entry *)charaPackEntry)->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x2B) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x21) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x2C) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x2D) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x2E) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x1F) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0x1A) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, ((Entry *)charaPackEntry)->kind[g_CharaNames], ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
    }
    Pak_ReleaseByName(name);
    Pak_Release(name);
    if (strlen(extra) != 0) {
        Pak_ReleaseByName(extra);
        Pak_Release(extra);
    }
}
}
