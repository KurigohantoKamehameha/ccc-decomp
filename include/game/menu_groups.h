#ifndef GAME_MENU_GROUPS_H
#define GAME_MENU_GROUPS_H

typedef struct MenuGroupData {
    int id;
    signed char ids[6][16];
    char pad64[0x5EC - 0x64];
} MenuGroupData;

typedef struct MenuGroups {
    int enabled[6];
    int related[6];
    int blocked[6];
    int f48;
    int slots[16];
    char pad8C[0x21C - 0x8C];
    unsigned char selected[6];
    char pad222[2];
    MenuGroupData data;
} MenuGroups;

#endif
