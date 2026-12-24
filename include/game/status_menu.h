#ifndef GAME_STATUS_MENU_H
#define GAME_STATUS_MENU_H

#include "game/layout.h"
#include "game/state_prop.h"
#include "game/panel_surface.h"
#include "game/gauge.h"
#include "game/file_ref.h"

typedef struct StatusPlayerPanel {
    Surface bars[2];
    Surface slash;
    Surface equipIcons[2];
    Surface equippedMarks[2];
    Gauge hpGauge;
    Gauge mpGauge;
} StatusPlayerPanel;

typedef struct StatusServantPanel {
    Surface frames[5];
    Surface statIcons[5];
    Surface ranks[5];
    Surface bars[5];
    Surface slashes[2];
    Surface skillIcon;
    Gauge hpGauge;
    Gauge mpGauge;
} StatusServantPanel;

typedef struct StatusExtraPanel {
    Surface rows[10];
    Surface icon;
    Surface surface370;
    Surface surface3C0;
} StatusExtraPanel;

typedef struct StatusMenuParams {
    unsigned char started;
#ifdef __cplusplus
    StatusMenuParams() {}
    StatusMenuParams(const StatusMenuParams &o) { started = o.started; }
#endif
} StatusMenuParams;

typedef struct StatusMenu {
    char pad0[0x14];
    char f14[0x1];
    char pad15[0x1F];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    StatusPlayerPanel player;
    StatusServantPanel servant;
    StatusExtraPanel extra;
    Layout indicator;
    FileRef text;
    StateProp state;
    StatusMenuParams params;
    char padFA1[0x3];
    int page;
    int shownPage;
    int skillsOpen;
    int column;
    int row;
    unsigned char finished;
    char padFB9[0x7];
} StatusMenu;

#endif
