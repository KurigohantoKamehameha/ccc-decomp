#include "game/battle_unit.h"
#include "game/actor_funcs.h"

extern "C" {
extern void *g_Sound;
extern const char s_pack_btl_s_1d_hougu[1], s_pack_btl_s_hougu[1];
void BattleUnit_ReleaseHougu(BattleUnit *);
int Chara_GetSlot(int);
int sprintf(char *, const char *, ...);
void LoadScreen_SetMode(int);
int Pak_Request(const char *, int, int, int, int);
int Sound_PlayVoice(void *, int, int, unsigned char, int, int);

inline void PlayVoice(int id, int ch, unsigned char z, int x, int y)
{
    Sound_PlayVoice(g_Sound, id, ch, z, x, y);
}

inline int Slot(BattleUnit *s)
{
    return Chara_GetSlot(*(int *)((char *)s + 0x18));
}

void BattleUnit_RequestHougu(BattleUnit *unit)
{
    char path[0x100];
    BattleUnit_ReleaseHougu(unit);
    int n = -1;
    if (((int)unit->actor))
        n = Actor_GetVariant(unit->actor);
    if (n < 0) {
        if (unit->kind == 0x2D)
            sprintf(path, s_pack_btl_s_1d_hougu, Chara_GetSlot(0x13), 1);
        else if (unit->kind == 0x21)
            sprintf(path, s_pack_btl_s_1d_hougu, Chara_GetSlot(0x12), 1);
        else {
            sprintf(path, s_pack_btl_s_hougu, Slot(unit), n);
        }
    } else {
        sprintf(path, s_pack_btl_s_1d_hougu, Slot(unit), n);
    }
    LoadScreen_SetMode(0);
    Pak_Request(path, 0x200, -1, 0, 0);
    unit->active = 0;
    if (unit->kind == 0x11)
        PlayVoice(0x33, 0, 0, 0, 0x7F);
    else if (unit->kind == 0x12 || unit->kind == 0x21)
        PlayVoice(0x32, 0, 0, 0, 0x7F);
    else if (unit->kind == 0x13 || unit->kind == 0x2D)
        PlayVoice(0x34, 0, 0, 0, 0x7F);
    else if (unit->kind == 0x14)
        PlayVoice(0x25, 0, 0, 0, 0x7F);
}
}
