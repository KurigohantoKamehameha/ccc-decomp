#include "game/actor_params.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/enemy_param_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern int g_CharaSoundBanks[30][2];
}

int CharaId_IsMaster(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 17) == 0) {
        return 0;
    }
    return 1;
}

int CharaId_IsNpc(int p0)
{
    if (p0 == 0xD0) {
        return 1;
    }
    if (p0 == 0xD1) {
        return 1;
    }
    if ((p0 < 152) != 0) {
        return 0;
    }
    if ((p0 < 211) == 0) {
        return 0;
    }
    return 1;
}

int CharaId_IsServantModel(int p0)
{
    if ((p0 < 17) != 0) {
        return 0;
    }
    if ((p0 < 47) == 0) {
        return 0;
    }
    return 1;
}

int CharaId_IsSilentServant(int p0)
{
    if ((p0 < 47) != 0) {
        return 0;
    }
    if ((p0 < 57) == 0) {
        return 0;
    }
    return 1;
}

int CharaId_IsEnemy(int p0)
{
    if (p0 == 0x19) {
        return 1;
    }
    if ((p0 < 57) != 0) {
        return 0;
    }
    if ((p0 < 152) == 0) {
        return 0;
    }
    return 1;
}

int CharaId_GetBase(int id)
{
    switch (id) {
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
        return 57;
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
        return 62;
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
        return 67;
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
        return 72;
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
        return 77;
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
        return 82;
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
        return 87;
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
        return 92;
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
        return 97;
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
        return 102;
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
        return 107;
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
        return 112;
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
        return 117;
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
        return 122;
    case 127:
    case 128:
    case 129:
    case 130:
    case 131:
        return 127;
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
        return 132;
    case 137:
    case 138:
    case 139:
    case 140:
    case 141:
        return 137;
    case 142:
    case 143:
    case 144:
    case 145:
    case 146:
        return 142;
    case 147:
    case 148:
    case 149:
    case 150:
    case 151:
        return 147;
    case 154:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
    case 182:
    case 208:
        return 158;
    case 183:
    case 184:
    case 185:
    case 186:
    case 187:
    case 188:
    case 189:
    case 190:
    case 191:
    case 192:
    case 193:
    case 194:
    case 195:
    case 196:
    case 197:
    case 198:
    case 199:
    case 200:
    case 201:
    case 202:
    case 203:
    case 204:
    case 205:
    case 206:
    case 207:
    case 209:
        return 183;
    default:
        return id;
    }
}

static inline int IsChara(int id)
{
    return id >= 0 && id < 0x28;
}

static inline int IsServant(int id)
{
    return id >= 0x28 && id < 0x96;
}

static inline int IsEnemy(int id)
{
    return id >= 0x96 && id < 0x100;
}

int CharaId_Kind(int id)
{
    if (id < 0 || id >= 0x100)
        return -1;
    if (IsChara(id))
        return 0;
    if (IsServant(id))
        return 1;
    if (IsEnemy(id))
        return 2;
    return -1;
}

int CharaId_GetClass(int kind)
{
    switch (kind) {
    case CHARA_SABER:
    case CHARA_GAWAIN:
        return 0;
    case CHARA_ARCHER:
        return 1;
    case CHARA_CASTER:
        return 6;
    case CHARA_GILGAMESH:
        return 0x23;
    case CHARA_CU_CHULAINN:
        return 2;
    case 0x16:
        return 3;
    case 0x17:
        return 5;
    case CHARA_ROBIN:
        return 1;
    case 0x19:
        return 6;
    case 0x1B:
        return 2;
    case 0x1C:
        return 4;
    case 0x1D:
        return 3;
    case CHARA_PASSIONLIP:
        return 0x20;
    case CHARA_MELTLILITH:
        return 0x20;
    case CHARA_BB_MOONCANCER:
        return 0x21;
    case CHARA_BB:
        return 0x21;
    case CHARA_ELIZABETH:
        return 2;
    case CHARA_KIARA:
        return 8;
    case CHARA_ELIZABETH_2:
        return 3;
    }
    return -1;
}

struct S1 {
    int names[1];
};

extern "C" {
extern S1 g_ServantClassNames;
}

int CharaId_GetClassName(int arg0)
{
    int result = CharaId_GetClass(arg0);
    if (result == -1) {
        return 0;
    }
    return g_ServantClassNames.names[result];
}

inline bool HasServantCam(int id)
{
    if (id == 0x11 || id == 0x12 || id == 0x13 || id == 0x14 || id == 0x26)
        return true;
    return false;
}

extern "C" int CharaId_HasAdvanceCam(int id)
{
    return HasServantCam(id);
}

extern "C" int CharaId_HasReturnCam(int id)
{
    return HasServantCam(id);
}

int CharaId_GetResourceIndex(int id)
{
    ServantParam servant;
    EnemyParam enemy;
    int result = 0;
    int kind = CharaId_Kind(id);
    switch (kind) {
    case 0:
        break;
    case 1: {
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, id, -1))
            result = servant.resourceIndex;
        break;
    }
    case 2: {
        if (EnemyParam_Copy((EnemyParam *)&enemy, id, 1))
            result = enemy.resourceIndex;
        break;
    }
    }
    return result;
}

int CharaId_GetHouguMotion(int id)
{
    int r = -1;
    if (id == CHARA_SABER)
        r = 7;
    else if (id == CHARA_ARCHER)
        r = 7;
    else if (id == CHARA_CASTER)
        r = 7;
    else if (id == CHARA_CU_CHULAINN)
        r = 7;
    else if (id == 0x16)
        r = 7;
    else if (id == 0x17)
        r = 7;
    else if (id == CHARA_ROBIN)
        r = 7;
    else if (id == 0x19)
        r = 7;
    else if (id == 0x1B)
        r = 7;
    else if (id == 0x1C)
        r = 7;
    else if (id == 0x1D)
        r = 7;
    else if (id == CHARA_GAWAIN)
        r = 7;
    else if (id == CHARA_ELIZABETH)
        r = 7;
    else if (id == CHARA_ELIZABETH_2)
        r = 7;
    else if (id == CHARA_ELIZABETH_PARTNER)
        r = 7;
    else if (id == CHARA_MELTLILITH)
        r = 7;
    else if (id == CHARA_BB)
        r = 7;
    else if (id == CHARA_KIARA)
        r = 7;
    else if (id == CHARA_PASSIONLIP)
        r = 7;
    else if (id == CHARA_KARNA)
        r = 7;
    else if (id == CHARA_GILGAMESH)
        r = 7;
    else if (id == CHARA_ARCHER_3)
        r = 7;
    else if (id == CHARA_CASTER_3)
        r = 7;
    else if (id == CHARA_GAWAIN_2)
        r = 7;
    return r;
}

struct Table {
    int v[30][2];

    Table()
    {
        for (int i = 0; i < 30; i++)
            for (int j = 0; j < 2; j++)
                v[i][j] = g_CharaSoundBanks[i][j];
    }

    int F(int id)
    {
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id)
                return v[i][1];
        return -1;
    }

    int Find(int id)
    {
        int r = -1;
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id) {
                r = v[i][1];
                break;
            }
        return r;
    }

    int Find2(int id)
    {
        int r;
        int i;
        for (i = 0; i < 30; i++)
            if (v[i][0] == id) {
                r = v[i][1];
                goto e;
            }
        r = -1;
    e:
        return r;
    }

    int Find3(int id)
    {
        for (int i = 0; i < 30; i++)
            if (v[i][0] == id) {
                return v[i][1];
            }
        return -1;
    }
};

int CharaId_GetSoundBank(int id)
{
    int r = -1;
    if (id >= 0 && id < 0x2F) {
        static Table t;
        r = t.F(id);
    } else if (id >= 0x39 && id < 0x98)
        r = 0x3E;
    return r;
}

int CharaId_LoadSoundBank(int arg0)
{
    int ret = 0;
    int r0 = CharaId_GetSoundBank(arg0);
    if (r0 != -1) {
        Sound_LoadBank((Sound *)g_Sound, r0);
        ret = 1;
    }
    return ret;
}

int CharaId_FreeSoundBank(int arg0)
{
    int ret = 0;
    int r0 = CharaId_GetSoundBank(arg0);
    if (r0 != -1) {
        Sound_FreeBank((Sound *)g_Sound, r0);
        ret = 1;
    }
    return ret;
}

void CharaId_GetVsImage(int kind, int *out)
{
    switch (kind) {
    case CHARA_SABER:
        *out = 0x1F80012;
        break;
    case CHARA_ARCHER:
        *out = 0x1F8000C;
        break;
    case CHARA_CASTER:
        *out = 0x1F8000F;
        break;
    case CHARA_GILGAMESH:
        *out = 0x1F8001E;
        break;
    case CHARA_ELIZABETH_PARTNER:
        *out = 0x1F8001C;
        break;
    case CHARA_GAWAIN:
        *out = 0x1F80012;
        break;
    default:
        *out = -1;
        break;
    }
}

int CharaId_IsServant(int arg0)
{
    if ((arg0 == CHARA_SABER) || (arg0 == CHARA_ARCHER) || (arg0 == CHARA_CASTER) || (arg0 == CHARA_GILGAMESH)) {
        return 1;
    }
    return 0;
}
