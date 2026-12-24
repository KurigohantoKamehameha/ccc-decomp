#include "game/funcs.h"
#include "game/bg_field.h"

extern "C" {
extern char D_08A1FBC0[1], D_08A1FBD8[1];
extern char D_08B6CA30[0x40];
extern unsigned char g_LevelRequested;
int Area_IsDungeon(int id);
int Area_UsesDungeonPaks(int id);
int Area_GetChapter(int id);
int Area_GetPakKind(int id);
void *memset(void *p, int c, unsigned int n);
int sprintf(char *buf, const char *fmt, ...);

int Field_RequestLevelPak(int id)
{
    BgField *bg;
    int lvl;
    if (Area_IsDungeon(id) != 0 || Area_UsesDungeonPaks(id) != 0) {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            bg->fieldLevel = -1;
            if (bg->dungeonLevel == Area_GetChapter(id))
                return 0;
            lvl = Area_GetChapter(id);
            if (lvl == -1)
                return 0;
            bg->dungeonLevel = lvl;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBC0, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    } else {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            bg->dungeonLevel = -1;
            if (bg->fieldLevel == Area_GetPakKind(id))
                return 0;
            lvl = Area_GetPakKind(id);
            bg->fieldLevel = lvl;
            if (lvl == -1)
                return 0;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBD8, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        g_LevelRequested = r;
        return r;
    }
}
}
