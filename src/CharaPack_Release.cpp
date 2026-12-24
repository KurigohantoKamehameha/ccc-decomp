struct Entry { char pad00[0x7C]; int kind; char pad80[8]; int id, sub; char pad90[0x1E]; unsigned char busy; };
extern "C" {
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
unsigned strlen(const char *);
void Pak_ReleaseByName(char *);
void Pak_Release(char *);
extern char g_CharaNames[1][5];
extern const char D_089AC420[1], D_089AC43C[1], D_089AC45C[1], D_089AC478[1], D_089AC58C[1];
extern const char D_089AC490[1], D_089AC4AC[1], D_089AC4C8[1], D_089AC4E4[1], D_089AC500[1], D_089AC51C[1], D_089AC538[1], D_089AC554[1], D_089AC570[1];
void CharaPack_Release(Entry *e)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (e->id != -1) {
        sprintf(name, D_089AC420, e->kind[g_CharaNames], e->id);
        if (e->kind == 0 || e->kind == 1) {
            if (e->sub != 1)
                sprintf(extra, D_089AC43C, e->kind[g_CharaNames], e->id, e->sub);
        }
    } else if (e->kind == 0x18) {
        if (e->sub != 1)
            sprintf(name, D_089AC45C, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, D_089AC478, e->kind[g_CharaNames]);
    } else if (e->kind == 0x2A) {
        sprintf(name, D_089AC490);
    } else if (e->kind == 0x2B) {
        sprintf(name, D_089AC4AC);
    } else if (e->kind == 0x21) {
        sprintf(name, D_089AC4C8);
    } else if (e->kind == 0x2C) {
        sprintf(name, D_089AC4E4);
    } else if (e->kind == 0x2D) {
        sprintf(name, D_089AC500);
    } else if (e->kind == 0xA) {
        sprintf(name, D_089AC51C);
    } else if (e->kind == 0x2E) {
        sprintf(name, D_089AC538);
    } else if (e->kind == 0x1F) {
        sprintf(name, D_089AC554);
    } else if (e->kind == 0x1A) {
        sprintf(name, D_089AC570);
    } else {
        if (e->sub != 1)
            sprintf(name, D_089AC58C, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, D_089AC478, e->kind[g_CharaNames]);
    }
    if (!e->busy) {
        Pak_ReleaseByName(name);
        Pak_Release(name);
        if (strlen(extra) != 0) {
            Pak_ReleaseByName(extra);
            Pak_Release(extra);
        }
    }
}
}
