#include "game/save.h"
#include "game/enemy_id_funcs.h"
extern "C" {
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
}
