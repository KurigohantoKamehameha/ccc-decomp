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
    char pad8C[0x184];
    int flagCount;
    float pulse;
    char pad218[0x4];
    unsigned char selected[6];
    char pad222[2];
    MenuGroupData data;
} MenuGroups;

#endif
