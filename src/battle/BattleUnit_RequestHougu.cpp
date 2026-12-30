#include "game/chara_funcs.h"
#include "game/battle_unit.h"
#include "game/actor_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"

extern "C" {
extern const char s_pack_btl_s_1d_hougu[1], s_pack_btl_s_hougu[1];

inline void PlayVoice(int id, int ch, unsigned char z, int x, int y)
{
    Sound_PlayVoice(g_Sound, id, ch, z, x, y);
}

inline int Slot(BattleUnit *unit)
{
    return (int)Chara_GetSlot(*(int *)((char *)unit + 0x18));
}

void BattleUnit_RequestHougu(BattleUnit *unit)
{
    char path[0x100];
    BattleUnit_ReleaseHougu(unit);
    int n = -1;
    if (((int)unit->actor))
        n = Actor_GetVariant(unit->actor);
    if (n < 0) {
        if (unit->kind == CHARA_CASTER_3)
            sprintf(path, s_pack_btl_s_1d_hougu, Chara_GetSlot(0x13), 1);
        else if (unit->kind == CHARA_ARCHER_3)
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
    if (unit->kind == CHARA_SABER)
        PlayVoice(0x33, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3)
        PlayVoice(0x32, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_CASTER || unit->kind == CHARA_CASTER_3)
        PlayVoice(0x34, 0, 0, 0, 0x7F);
    else if (unit->kind == CHARA_GILGAMESH)
        PlayVoice(0x25, 0, 0, 0, 0x7F);
}
}
