#include "game/bg_field.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char D_08A20220[1], D_08A20238[1];
extern unsigned char g_ResidentRequested;

int Field_RequestResidentPak(int id)
{
    char a[256], b[256];
    int k;
    BgField *bg;
    if (Area_IsDungeon(id) != 0 || Area_UsesDungeonPaks(id) != 0) {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            k = 1;
            if (bg->residentKind == k)
                return 0;
            bg->residentKind = k;
            sprintf(a, D_08A20220);
            Pak_Request(a, 0, -1, 0, 0);
        }
    } else {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            k = 2;
            if (bg->residentKind == k)
                return 0;
            bg->residentKind = k;
            sprintf(b, D_08A20238);
            Pak_Request(b, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        g_ResidentRequested = r;
        return r;
    }
}
}
