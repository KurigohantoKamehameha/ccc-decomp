struct Entry { char pad00[0x7C]; int kind; char pad80[8]; int id, sub; char pad90[0x21]; unsigned char fB1; };
extern "C" {
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
unsigned strlen(const char *);
void Pak_Request(const char *, int, int, int, int);
extern char g_CharaNames[1][5];
extern const char D_089AC5A8[1], D_089AC5D4[1], D_089AC6C8[1], D_089AC5C0[1], D_089AC6E0[1], D_089AC5F0[1], D_089AC608[1], D_089AC620[1], D_089AC638[1], D_089AC650[1], D_089AC668[1], D_089AC680[1], D_089AC698[1], D_089AC6B0[1];
void CharaPack_Request(Entry *e)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (e->id != -1) {
        sprintf(name, D_089AC5A8, e->kind[g_CharaNames], e->id);
        if (e->kind == 0 || e->kind == 1) {
            if (e->sub != 1)
                sprintf(extra, D_089AC5D4, e->kind[g_CharaNames], e->id, e->sub);
        }
    } else if (e->kind == 0x2A) {
        sprintf(name, D_089AC5F0);
    } else if (e->kind == 0x2B) {
        sprintf(name, D_089AC608);
    } else if (e->kind == 0x21) {
        sprintf(name, D_089AC620);
    } else if (e->kind == 0x2C) {
        sprintf(name, D_089AC638);
    } else if (e->kind == 0x2D) {
        sprintf(name, D_089AC650);
    } else if (e->kind == 0xA) {
        sprintf(name, D_089AC668);
    } else if (e->kind == 0x2E) {
        sprintf(name, D_089AC680);
    } else if (e->kind == 0x1F) {
        sprintf(name, D_089AC698);
    } else if (e->kind == 0x1A) {
        sprintf(name, D_089AC6B0);
    } else if (e->kind == 0x18) {
        if (e->sub != 1)
            sprintf(name, D_089AC6C8, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, D_089AC5C0, e->kind[g_CharaNames]);
    } else {
        if (e->sub != 1)
            sprintf(name, D_089AC6E0, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, D_089AC5C0, e->kind[g_CharaNames]);
    }
    if (e->kind == 1 || e->kind == 0 || e->kind == 0x11 || e->kind == 0x12 || e->kind == 0x13 || e->kind == 0x14)
        Pak_Request(name, 0, -1, 0, 0);
    else if (e->fB1)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
}
