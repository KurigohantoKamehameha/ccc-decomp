struct Entry {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x21];
    unsigned char async;
};

extern "C" {
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
unsigned strlen(const char *);
void Pak_Request(const char *, int, int, int, int);
extern char g_CharaNames[1][5];
extern const char s_pack_chara_pack_s_1d[1], s_pack_chara_pack_s_1d_1d[1], s_pack_chara_pack_s_d[1],
    s_pack_chara_pack_s[1], s_pack_chara_pack_s_d_2[1], s_pack_chara_pack_ner_2[1], s_pack_chara_pack_emi_2[1],
    s_pack_chara_pack_emi_3[1], s_pack_chara_pack_tam_2[1], s_pack_chara_pack_tam_3[1], s_pack_chara_pack_rin_2[1],
    s_pack_chara_pack_gil_2[1], s_pack_chara_pack_gaw_2[1], s_pack_chara_pack_rob_2[1];

void CharaPack_Request(Entry *e)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (e->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d, e->kind[g_CharaNames], e->id);
        if (e->kind == 0 || e->kind == 1) {
            if (e->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d, e->kind[g_CharaNames], e->id, e->sub);
        }
    } else if (e->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2);
    } else if (e->kind == 0x2B) {
        sprintf(name, s_pack_chara_pack_emi_2);
    } else if (e->kind == 0x21) {
        sprintf(name, s_pack_chara_pack_emi_3);
    } else if (e->kind == 0x2C) {
        sprintf(name, s_pack_chara_pack_tam_2);
    } else if (e->kind == 0x2D) {
        sprintf(name, s_pack_chara_pack_tam_3);
    } else if (e->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2);
    } else if (e->kind == 0x2E) {
        sprintf(name, s_pack_chara_pack_gil_2);
    } else if (e->kind == 0x1F) {
        sprintf(name, s_pack_chara_pack_gaw_2);
    } else if (e->kind == 0x1A) {
        sprintf(name, s_pack_chara_pack_rob_2);
    } else if (e->kind == 0x18) {
        if (e->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, s_pack_chara_pack_s, e->kind[g_CharaNames]);
    } else {
        if (e->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_2, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, s_pack_chara_pack_s, e->kind[g_CharaNames]);
    }
    if (e->kind == 1 || e->kind == 0 || e->kind == 0x11 || e->kind == 0x12 || e->kind == 0x13 || e->kind == 0x14)
        Pak_Request(name, 0, -1, 0, 0);
    else if (e->async)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
}
