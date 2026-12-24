#ifndef GAME_MENU_ICONS_H
#define GAME_MENU_ICONS_H

typedef struct MenuIcon {
    char data[0x50];
} MenuIcon;

typedef struct IconMenu {
    char pad00[0x6D0];
    MenuIcon icons[5];
    char pad860[0x1224 - 0x860];
    int selection;
    char pad1228[0x1320 - 0x1228];
    char records[0x1904 - 0x1320];
    signed char images[5];
} IconMenu;

#endif
