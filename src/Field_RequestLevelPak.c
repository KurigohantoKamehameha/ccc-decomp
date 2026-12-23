#include "game/funcs.h"
typedef struct BgField { char pad0[0x1A4]; int lvlA; int lvlB; } BgField;
extern char D_08A1FBC0[1], D_08A1FBD8[1];
extern char D_08B6CA30[0x40];
extern unsigned char D_08A2B544;
int Area_IsDungeon(int id);
int func_0896B24C(int id);
int Area_GetChapter(int id);
int Area_GetPakKind(int id);
void *memset(void *p, int c, unsigned int n);
int sprintf(char *buf, const char *fmt, ...);
int Field_RequestLevelPak(int id)
{
    BgField *bg;
    int lvl;
    if (Area_IsDungeon(id) != 0 || func_0896B24C(id) != 0) {
        bg = BgField_Get();
        if (bg != 0) {
            bg->lvlB = -1;
            if (bg->lvlA == Area_GetChapter(id))
                return 0;
            lvl = Area_GetChapter(id);
            if (lvl == -1)
                return 0;
            bg->lvlA = lvl;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBC0, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    } else {
        bg = BgField_Get();
        if (bg != 0) {
            bg->lvlA = -1;
            if (bg->lvlB == Area_GetPakKind(id))
                return 0;
            lvl = Area_GetPakKind(id);
            bg->lvlB = lvl;
            if (lvl == -1)
                return 0;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBD8, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        D_08A2B544 = r;
        return r;
    }
}
