#include "game/actor_params.h"
#include "game/chara_id_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/save.h"

inline int ClampR(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int EnemyId_GetIndex(int item)
{
    int id = item;
    int r;
    if (id >= 57 && id < 152)
        r = ClampR(item - 57, 0, 109);
    else
        r = -1;
    return r;
}

int EnemyId_IsGroup6FMember(int arg0)
{
    if ((arg0 == 0x6B) || (arg0 == 0x6C) || (arg0 == 0x6D) || (arg0 == 0x6E)) {
        return 1;
    }
    return 0;
}

int EnemyId_IsSkill21Target(int a)
{
    int r = 0;
    switch (a) {
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x18:
    case 0x1A:
    case 0x1E:
    case 0x1F:
    case 0x21:
    case 0x29:
    case 0x2B:
    case 0x2E:
        r = 1;
        break;
    }
    return r;
}

int EnemyId_GetBand(int id)
{
    if (id >= 0 && id < 26) {
        return 0;
    }
    if (id >= 26 && id < 52) {
        return 1;
    }
    if (id >= 52 && id < 77) {
        return 2;
    }
    if (id >= 77 && id < 103) {
        return 3;
    }
    if (id >= 103 && id < 128) {
        return 4;
    }
    if (id >= 128 && id < 192) {
        return 5;
    }
    if (id >= 192) {
        if (id < 255) {
            return 6;
        }
    }
    return 7;
}

int EnemyId_GetKillCount(int arg0)
{
    int r = -1;
    int i = EnemyId_GetIndex(arg0);
    if (i != -1)
        r = g_Save.enemyKills[i];
    return r;
}

int EnemyId_GetRank(int id, int item)
{
    int ret = 0;
    int r0 = EnemyId_GetIndex(item);
    if (r0 != -1) {
        int r1 = EnemyId_GetKillCount(item);
        int r2 = EnemyId_GetRankForKills(id, r1);
        ret = r2;
    }
    return ret;
}

int EnemyId_GetRankForKills(int id, int n)
{
    EnemyParam p;
    int r = 0;
    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0, i = 0;
    if (CharaId_Kind(id) == 2 && EnemyParam_Copy((EnemyParam *)&p, id, 1)) {
        a = p.killRanks[0];
        b = p.killRanks[1];
        c = p.killRanks[2];
        d = p.killRanks[3];
        e = p.killRanks[4];
        f = p.killRanks[5];
        g = p.killRanks[6];
        h = p.killRanks[7];
        i = p.killRanks[8];
    }
    if (n >= i)
        r = 9;
    else if (n >= h)
        r = 8;
    else if (n >= g)
        r = 7;
    else if (n >= f)
        r = 6;
    else if (n >= e)
        r = 5;
    else if (n >= d)
        r = 4;
    else if (n >= c)
        r = 3;
    else if (n >= b)
        r = 2;
    else if (n >= a)
        r = 1;
    return r;
}

int EnemyId_GetGroupRank(int id, int item)
{
    int ret = 0;
    int r0 = EnemyId_GetIndex(item);
    if (r0 != -1) {
        int r1 = EnemyId_GetGroupKillCount(item);
        int r2 = EnemyId_GetRankForKills(id, r1);
        ret = r2;
    }
    return ret;
}

int EnemyId_GetGroupKillCount(int id)
{
    int a[4] = {0, 0, 0, 0};
    switch (id) {
    case 0x3D:
        a[0] = EnemyId_GetIndex(0x39);
        a[1] = EnemyId_GetIndex(0x3A);
        a[2] = EnemyId_GetIndex(0x3B);
        a[3] = EnemyId_GetIndex(0x3C);
        break;
    case 0x42:
        a[0] = EnemyId_GetIndex(0x3E);
        a[1] = EnemyId_GetIndex(0x3F);
        a[2] = EnemyId_GetIndex(0x40);
        a[3] = EnemyId_GetIndex(0x41);
        break;
    case 0x47:
        a[0] = EnemyId_GetIndex(0x43);
        a[1] = EnemyId_GetIndex(0x44);
        a[2] = EnemyId_GetIndex(0x45);
        a[3] = EnemyId_GetIndex(0x46);
        break;
    case 0x4C:
        a[0] = EnemyId_GetIndex(0x48);
        a[1] = EnemyId_GetIndex(0x49);
        a[2] = EnemyId_GetIndex(0x4A);
        a[3] = EnemyId_GetIndex(0x4B);
        break;
    case 0x51:
        a[0] = EnemyId_GetIndex(0x4D);
        a[1] = EnemyId_GetIndex(0x4E);
        a[2] = EnemyId_GetIndex(0x4F);
        a[3] = EnemyId_GetIndex(0x50);
        break;
    case 0x56:
        a[0] = EnemyId_GetIndex(0x52);
        a[1] = EnemyId_GetIndex(0x53);
        a[2] = EnemyId_GetIndex(0x54);
        a[3] = EnemyId_GetIndex(0x55);
        break;
    case 0x5B:
        a[0] = EnemyId_GetIndex(0x57);
        a[1] = EnemyId_GetIndex(0x58);
        a[2] = EnemyId_GetIndex(0x59);
        a[3] = EnemyId_GetIndex(0x5A);
        break;
    case 0x60:
        a[0] = EnemyId_GetIndex(0x5C);
        a[1] = EnemyId_GetIndex(0x5D);
        a[2] = EnemyId_GetIndex(0x5E);
        a[3] = EnemyId_GetIndex(0x5F);
        break;
    case 0x65:
        a[0] = EnemyId_GetIndex(0x61);
        a[1] = EnemyId_GetIndex(0x62);
        a[2] = EnemyId_GetIndex(0x63);
        a[3] = EnemyId_GetIndex(0x64);
        break;
    case 0x6A:
        a[0] = EnemyId_GetIndex(0x66);
        a[1] = EnemyId_GetIndex(0x67);
        a[2] = EnemyId_GetIndex(0x68);
        a[3] = EnemyId_GetIndex(0x69);
        break;
    case 0x6F:
        a[0] = EnemyId_GetIndex(0x6B);
        a[1] = EnemyId_GetIndex(0x6C);
        a[2] = EnemyId_GetIndex(0x6D);
        a[3] = EnemyId_GetIndex(0x6E);
        break;
    case 0x74:
        a[0] = EnemyId_GetIndex(0x70);
        a[1] = EnemyId_GetIndex(0x71);
        a[2] = EnemyId_GetIndex(0x72);
        a[3] = EnemyId_GetIndex(0x73);
        break;
    case 0x79:
        a[0] = EnemyId_GetIndex(0x75);
        a[1] = EnemyId_GetIndex(0x76);
        a[2] = EnemyId_GetIndex(0x77);
        a[3] = EnemyId_GetIndex(0x78);
        break;
    case 0x7E:
        a[0] = EnemyId_GetIndex(0x7A);
        a[1] = EnemyId_GetIndex(0x7B);
        a[2] = EnemyId_GetIndex(0x7C);
        a[3] = EnemyId_GetIndex(0x7D);
        break;
    case 0x83:
        a[0] = EnemyId_GetIndex(0x7F);
        a[1] = EnemyId_GetIndex(0x80);
        a[2] = EnemyId_GetIndex(0x81);
        a[3] = EnemyId_GetIndex(0x82);
        break;
    case 0x88:
        a[0] = EnemyId_GetIndex(0x84);
        a[1] = EnemyId_GetIndex(0x85);
        a[2] = EnemyId_GetIndex(0x86);
        a[3] = EnemyId_GetIndex(0x87);
        break;
    case 0x8D:
        a[0] = EnemyId_GetIndex(0x89);
        a[1] = EnemyId_GetIndex(0x8A);
        a[2] = EnemyId_GetIndex(0x8B);
        a[3] = EnemyId_GetIndex(0x8C);
        break;
    case 0x92:
        a[0] = EnemyId_GetIndex(0x8E);
        a[1] = EnemyId_GetIndex(0x8F);
        a[2] = EnemyId_GetIndex(0x90);
        a[3] = EnemyId_GetIndex(0x91);
        break;
    case 0x97:
        a[0] = EnemyId_GetIndex(0x93);
        a[1] = EnemyId_GetIndex(0x94);
        a[2] = EnemyId_GetIndex(0x95);
        a[3] = EnemyId_GetIndex(0x96);
        break;
    }
    int sum = 0;
    for (unsigned int i = 0; i < 4; i++) {
        if (a[i] != -1)
            sum += ((int *)&g_Save.enemyKills)[a[i]];
    }
    return sum;
}
