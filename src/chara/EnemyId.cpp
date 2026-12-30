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

int EnemyId_IsGroup6FMember(int id)
{
    if (id == 0x6B || id == 0x6C || id == 0x6D || id == 0x6E)
        return 1;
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

int EnemyId_GetKillCount(int id)
{
    int kills = -1;
    int i = EnemyId_GetIndex(id);
    if (i != -1)
        kills = g_Save.enemyKills[i];
    return kills;
}

int EnemyId_GetRank(int id, int item)
{
    int ret = 0;
    int index = EnemyId_GetIndex(item);
    if (index != -1) {
        int killCount = EnemyId_GetKillCount(item);
        int rankForKills = EnemyId_GetRankForKills(id, killCount);
        ret = rankForKills;
    }
    return ret;
}

int EnemyId_GetRankForKills(int id, int n)
{
    EnemyParam p;
    int r = 0;
    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0, i = 0;
    if (CharaId_Kind(id) == 2 && EnemyParam_Copy(&p, id, 1)) {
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
    int index = EnemyId_GetIndex(item);
    if (index != -1) {
        int groupKillCount = EnemyId_GetGroupKillCount(item);
        int rankForKills = EnemyId_GetRankForKills(id, groupKillCount);
        ret = rankForKills;
    }
    return ret;
}

// The strongest enemy of a group comes right after the four others.
#define GROUP(leader)                                                                                                  \
    case leader:                                                                                                       \
        members[0] = EnemyId_GetIndex(leader - 4);                                                                     \
        members[1] = EnemyId_GetIndex(leader - 3);                                                                     \
        members[2] = EnemyId_GetIndex(leader - 2);                                                                     \
        members[3] = EnemyId_GetIndex(leader - 1);                                                                     \
        break

int EnemyId_GetGroupKillCount(int id)
{
    int members[4] = {0, 0, 0, 0};
    switch (id) {
        GROUP(0x3D);
        GROUP(0x42);
        GROUP(0x47);
        GROUP(0x4C);
        GROUP(0x51);
        GROUP(0x56);
        GROUP(0x5B);
        GROUP(0x60);
        GROUP(0x65);
        GROUP(0x6A);
        GROUP(0x6F);
        GROUP(0x74);
        GROUP(0x79);
        GROUP(0x7E);
        GROUP(0x83);
        GROUP(0x88);
        GROUP(0x8D);
        GROUP(0x92);
        GROUP(0x97);
    }
    int sum = 0;
    for (unsigned int i = 0; i < 4; i++) {
        if (members[i] != -1)
            sum += ((int *)&g_Save.enemyKills)[members[i]];
    }
    return sum;
}
