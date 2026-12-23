#include "game/dungeon_hud.h"

int DungeonHud_PopMessage(struct DungeonHud *); void func_08873E34(void *, void *, int); void func_088740E4(void *, int); int func_088740EC(void *); void func_08874300(void *);
void DungeonHud_UpdateMessage(struct DungeonHud *o){ int t; switch (o->state) { case 0: if (!DungeonHud_PopMessage(o)) break; func_08873E34(o->messagePopup, o->currentMessage, 0); o->shownMessageId = o->currentMessageId; o->state++; o->f2698 = 0; case 1: t = o->f2698; if ((t >= 0x1F && o->messageCount) || o->messageTime < t) { func_088740E4(o->messagePopup, 3); o->state++; } else { o->f2698 = t + 1; break; } case 2: if (!func_088740EC(o->messagePopup)) { o->state = 0; o->messageSide = 0; } break; } if (o->state) func_08874300(o->messagePopup); }
