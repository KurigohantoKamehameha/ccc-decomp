#include "game/addr.h"
#include "game/area_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/save.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"
#include "game/chara_ids.h"

int Area_GetBattleArea(int areaId)
{
    int result = -1;
    switch (areaId) {
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x3E7:
        result = 0x82;
        break;
    case 0x46:
    case 0x4F:
        result = 0x8B;
        break;
    case 0x3F:
    case 0x5D:
    case 0x5E:
    case 0x5F:
        result = 0x83;
        break;
    case 0x40:
    case 0x60:
    case 0x61:
    case 0x62:
        result = 0x84;
        break;
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x7A:
        result = 0x85;
        break;
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x74:
    case 0x7C:
        result = 0x86;
        break;
    case 0x384:
        result = 0x86;
        break;
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x7B:
        result = 0x87;
        break;
    case 0x6E:
        result = 0x89;
        break;
    case 0x70:
        result = 0x8A;
        break;
    case 0x96:
        result = 0x96;
        break;
    case 0x97:
        result = 0x97;
        break;
    case 0x98:
        result = 0x98;
        break;
    case 0x99:
        result = 0x99;
        break;
    case 0x9A:
        result = 0x9A;
        break;
    case 0x9B:
        result = 0x9B;
        break;
    case 0x9C:
        result = 0x9C;
        break;
    case 0x9D:
        result = 0x9D;
        break;
    case 0xA2:
        result = 0xA2;
        break;
    case 0x385:
        result = 0x9A;
        break;
    case 0x88:
        result = 0x88;
        break;
    case 0xB4:
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
    case 0xC6:
    case 0xC7:
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
    case 0xCE:
    case 0xCF:
    case 0xD0:
    case 0xD1:
        result = 0x8C;
        break;
    case 0x45:
        if (Var_Get(VAR_SERVANT_ID) == CHARA_SABER) {
            result = 0x9E;
        } else if (Var_Get(VAR_SERVANT_ID) == CHARA_ARCHER) {
            result = 0x9F;
        } else if (Var_Get(VAR_SERVANT_ID) == CHARA_CASTER) {
            result = 0xA0;
        } else if (Var_Get(VAR_SERVANT_ID) == CHARA_GILGAMESH) {
            result = 0xA1;
        }
        break;
    }
    return result;
}

int Area_GetPakKind(int areaId)
{
    switch (areaId) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 20:
    case 21:
    case 22:
    case 23:
    case 50:
        return 1;
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 37:
        return 2;
    }
    return -1;
}

int Area_GetChapter(int id)
{
    switch (id) {
    case 0x3B + 0x3:
    case 0x3B + 0x1F:
    case 0x3B + 0x20:
    case 0x3B + 0x21:
    case 0x3B + 0x38:
        return 1;
    case 0x3B + 0x4:
    case 0x3B + 0x22:
    case 0x3B + 0x23:
    case 0x3B + 0x24:
    case 0x3B + 0x37:
        return 2;
    case 0x3B + 0x5:
    case 0x3B + 0x25:
    case 0x3B + 0x26:
    case 0x3B + 0x27:
        return 3;
    case 0x3B + 0x6:
    case 0x3B + 0x28:
    case 0x3B + 0x29:
    case 0x3B + 0x2A:
    case 0x3B + 0x3F:
        return 4;
    case 0x3B + 0xA:
    case 0x3B + 0x31:
    case 0x3B + 0x32:
        return 5;
    case 0x3B + 0x7:
    case 0x3B + 0xE:
    case 0x3B + 0x2B:
    case 0x3B + 0x2C:
    case 0x3B + 0x2D:
    case 0x3B + 0x33:
    case 0x3B + 0x39:
    case 0x3B + 0x41:
        return 6;
    case 0x3B + 0x8:
    case 0x3B + 0x2E:
    case 0x3B + 0x2F:
    case 0x3B + 0x30:
    case 0x3B + 0x3A:
    case 0x3B + 0x3B:
    case 0x3B + 0x3C:
    case 0x3B + 0x40:
        return 7;
    case 0x3B + 0x0:
    case 0x3B + 0x9:
    case 0x3B + 0x34:
    case 0x3B + 0x35:
    case 0x3B + 0x3E:
    case 0x3B + 0x4D:
    case 0x3B + 0x79:
        return 8;
    case 0x3B + 0x1:
        return 9;
    case 0x3B + 0x5B:
        return 0xB;
    case 0x3B + 0x5C:
        return 0xC;
    case 0x3B + 0x5D:
        return 0xD;
    case 0x3B + 0x5E:
        return 0xE;
    case 0x3B + 0x5F:
        return 0xF;
    case 0x3B + 0x60:
        return 0x10;
    case 0x3B + 0x61:
    case 0x3B + 0x62:
        return 0x11;
    case 0x3B + 0xB:
        if (Var_Get(VAR_CHAPTER) == 2)
            return 2;
        if (Var_Get(VAR_CHAPTER) == 4)
            return 4;
        if (Var_Get(VAR_CHAPTER) == 5)
            return 5;
        return -1;
    default:
        break;
    }
    return -1;
}

int Area_GetSaveIndex(int areaId)
{
    switch (areaId) {
    case 0x5A:
        return 0x0;
    case 0x5B:
        return 0x1;
    case 0x5C:
        return 0x2;
    case 0x3E:
        return 0x3;
    case 0x72:
        return 0x4;
    case 0x5D:
        return 0x5;
    case 0x5E:
        return 0x6;
    case 0x5F:
        return 0x7;
    case 0x3F:
        return 0x8;
    case 0x60:
        return 0x9;
    case 0x61:
        return 0xA;
    case 0x62:
        return 0xB;
    case 0x40:
        return 0xC;
    case 0x63:
        return 0xD;
    case 0x64:
        return 0xE;
    case 0x65:
        return 0xF;
    case 0x41:
        return 0x10;
    case 0x6C:
        return 0x11;
    case 0x6D:
        return 0x12;
    case 0x45:
        return 0x13;
    case 0x66:
        return 0x14;
    case 0x67:
        return 0x15;
    case 0x68:
        return 0x16;
    case 0x42:
        return 0x17;
    case 0x6E:
        return 0x18;
    case 0x49:
        return 0x19;
    case 0x69:
        return 0x1A;
    case 0x6A:
    case 0x75:
        return 0x1B;
    case 0x6B:
    case 0x7B:
        return 0x1C;
    case 0x43:
        return 0x1D;
    case 0x44:
    case 0x6F:
        return 0x1F;
    case 0x70:
        return 0x20;
    case 0xB4:
        return 0x21;
    case 0xB5:
        return 0x22;
    case 0xB6:
        return 0x23;
    case 0xB7:
        return 0x24;
    case 0xB8:
        return 0x25;
    case 0xB9:
        return 0x26;
    case 0xBA:
        return 0x27;
    case 0xBB:
        return 0x28;
    case 0xBC:
        return 0x29;
    case 0xBD:
        return 0x2A;
    case 0xBE:
        return 0x2B;
    case 0xBF:
        return 0x2C;
    case 0xC0:
        return 0x2D;
    case 0xC1:
        return 0x2E;
    case 0xC2:
        return 0x2F;
    case 0xC3:
        return 0x30;
    case 0xC4:
        return 0x31;
    case 0xC5:
        return 0x32;
    case 0xC6:
        return 0x33;
    case 0xC7:
        return 0x34;
    case 0xC8:
        return 0x35;
    case 0xC9:
        return 0x36;
    case 0xCA:
        return 0x37;
    case 0xCB:
        return 0x38;
    case 0xCC:
        return 0x39;
    case 0xCD:
        return 0x3A;
    case 0xCE:
        return 0x3B;
    case 0xCF:
        return 0x3C;
    case 0xD0:
        return 0x3D;
    case 0xD1:
        return 0x3E;
    }
    return -1;
}

int Area_GetStartFloor(int areaId)
{
    int id;
    id = areaId;
    if (id == 0x5A) {
        return 1;
    }
    return Area_GetFloor(areaId);
}

int Area_GetFloor(int areaId)
{
    switch (areaId) {
    case 90:
        return 1;
    case 91:
        return 2;
    case 92:
        return 3;
    case 62:
        return 3;
    case 93:
        return 4;
    case 114:
        return 4;
    case 94:
        return 5;
    case 95:
        return 6;
    case 63:
        return 6;
    case 96:
        return 7;
    case 97:
        return 8;
    case 98:
        return 9;
    case 64:
        return 9;
    case 99:
        return 10;
    case 100:
        return 11;
    case 101:
        return 12;
    case 65:
        return 12;
    case 102:
        return 13;
    case 103:
        return 14;
    case 104:
        return 15;
    case 66:
        return 15;
    case 105:
        return 16;
    case 106:
        return 17;
    case 117:
        return 17;
    case 107:
        return 18;
    case 123:
        return 18;
    case 67:
        return 18;
    case 0x44:
    case 0x6F:
    case 0x79:
        return 19;
    case 0xB4:
        return 20;
    }
    return 1;
}

int Area_GetFloorTextId(int areaId)
{
    switch (areaId) {
    case 90:
        return 0x66E;
    case 91:
        return 0x671;
    case 92:
    case 62:
        return 0x674;
    case 93:
        return 0x677;
    case 94:
        return 0x67A;
    case 95:
    case 63:
        return 0x67D;
    case 96:
        return 0x680;
    case 97:
        return 0x683;
    case 98:
    case 64:
        return 0x686;
    case 99:
        return 0x689;
    case 100:
        return 0x68C;
    case 101:
    case 65:
        return 0x68F;
    case 102:
        return 0x692;
    case 103:
        return 0x695;
    case 104:
    case 73:
    case 66:
        return 0x698;
    case 105:
        return 0x69B;
    case 117:
    case 106:
        return 0x69E;
    case 123:
    case 107:
    case 69:
    case 68:
    case 67:
        return 0x6A1;
    }
    return -1;
}

int Area_UsesSecondAnkle(int areaId)
{
    switch (areaId) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return 1;
    }
    return 0;
}

int Area_IsDungeon(Addr id)
{
    switch (id) {
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x49:
    case 0x4B:
    case 0x4F:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x88:
    case 0xB4:
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
    case 0xC6:
    case 0xC7:
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
    case 0xCE:
    case 0xCF:
    case 0xD0:
    case 0xD1:
    case 0x1AC:
    case 0x384:
    case 0x385:
    case 0x386:
    case 0x387:
    case 0x388:
    case 0x389:
    case 0x38A:
    case 0x38B:
    case 0x38C:
    case 0x38D:
    case 0x38E:
    case 0x3E7:
        return 1;
    }
    return 0;
}

int Area_UsesMotionPak4(void)
{
    if ((g_GameState.area < 32) != 0) {
        return 0;
    }
    if ((g_GameState.area < 34) == 0) {
        return 0;
    }
    return 0x1;
}

int Area_UsesDungeonPaks(int areaId)
{
    switch (areaId) {
    case 136:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
        return 1;
    }
    return 0;
}

unsigned int Area_GetColor(int id)
{
    switch (id) {
    case 0x3E:
    case 0x5A:
    case 0x5B:
    case 0x5C:
        return 0xB4003C69;
    case 0x73:
        return 0xC80A0000;
    case 0x82:
        return 0xC8322D00;
    case 0x3F:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x72:
        return 0xAA502300;
    case 0x83:
        return 0xC8410F00;
    case 0x40:
    case 0x60:
    case 0x61:
    case 0x62:
        return 0xB46E3200;
    case 0x84:
        return 0xBE503200;
    case 0x41:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x7A:
        return 0xB4694600;
    case 0x85:
        return 0xB9324100;
    case 0x42:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x74:
    case 0x7C:
        return 0xB4375000;
    case 0x86:
        return 0x96500028;
    case 0x43:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x7B:
        return 0xB4500028;
    case 0x87:
        return 0x9650002D;
    case 0x6D:
        return 0xB414005A;
    case 0x45:
    case 0x88:
        return 0xB92D1E0F;
    case 0x49:
    case 0x6E:
        return 0xB414005A;
    case 0x89:
        return 0xB90F005A;
    case 0x70:
        return -1;
    case 0x8A:
        return 0x9B50002D;
    case 0x6C:
        return 0xFF140000;
    case 0x3B:
    case 0x44:
    case 0x6F:
    case 0xB4:
        return -1;
    case 0x8C:
        return 0xD2280000;
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        return 0x9B503200;
    case 0x96:
    case 0x97:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
        return 0xB900143C;
    case 0x9C:
        return 0xD2502800;
    case 0x9D:
        return 0xB42D1923;
    case 0x46:
    case 0x4F:
    case 0x8B:
        return 0xFF0A0000;
    case 0xA2:
        return 0xFF1E000F;
    case 0xAA:
        return 0xD2000F64;
    case 0xAB:
    case 0xAE:
        return 0xD2000A32;
    case 0xAC:
    case 0xAF:
        return 0xD2000A32;
    case 0xAD:
        return -1;
    }
    return 0;
}

void Area_SpawnEffect(int a)
{
    switch (a) {
    case 2:
        FieldEffect_Spawn(0x22C2000);
        break;
    case 10:
        FieldEffect_Spawn(0x22C2014);
        break;
    }
}

int Area_IsStoryPast(void)
{
    int v = Var_Get(VAR_STORY_PROGRESS);
    switch (g_GameState.area) {
    case 0x5A:
        return v >= 0x4BB;
    case 0x5B:
        return v >= 0x50B;
    case 0x5C:
        return v >= 0x7D1;
    case 0x5D:
        return v >= 0x85D;
    case 0x5E:
        return v >= 0x8FD;
    case 0x5F:
        return v >= 0xBB9;
    case 0x60:
        return v >= 0xC8B;
    case 0x61:
        return v >= 0xD53;
    case 0x62:
        return v >= 0xFA1;
    case 0x63:
        return v >= 0x1037;
    case 0x64:
        return v >= 0x109B;
    case 0x65:
        return v >= 0x1389;
    case 0x66:
        return v >= 0x140B;
    case 0x67:
        return v >= 0x145B;
    case 0x68:
    case 0x76:
    case 0x77:
        return v >= 0x14A2;
    case 0x69:
        return v >= 0x17E1;
    case 0x6A:
    case 0x75:
        return v >= 0x18D9;
    case 0x6B:
    case 0x7B:
        return v >= 0x1947;
    default:
        return 0;
    }
}

int Area_AllowsAiRules(void)
{
    switch (g_GameState.area) {
    case 0x3C:
    case 0x45:
    case 0x6C:
    case 0x6D:
        return 0;
    }
    return 1;
}
