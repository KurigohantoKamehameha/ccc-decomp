#include "game/chara_ids.h"
#include "game/actor_funcs.h"
#include "game/chara_ids.h"
#include "game/save.h"
#include "game/flag_funcs.h"
#include "game/save_funcs.h"
#include "game/var_funcs.h"
#include "game/chara_pack_entry_globals.h"
#include "game/save_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"

inline int Fix(int v)
{
    int r = -1;
    if (v >= 0)
        r = v;
    return r;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void Save_SetResumePoint(int mode, int a, int b)
{
    g_Save.startFlags &= ~7;
    g_Save.resumeArea = Fix(a);
    g_Save.resumeEntryPoint = Fix(b);
    switch (mode) {
    case 0:
        g_Save.resumeX = 0;
        g_Save.resumeY = 0;
        g_Save.resumeZ = 0;
        g_Save.resumeYaw = 0;
        g_ResumePosX = 0;
        D_08B29654 = 0;
        g_ResumePosZ = 0;
        g_HasResumePoint = 0;
        g_Save.startFlags |= 2;
        break;
    case 1:
        Actor *p = Actor_FindByKind(0);
        Actor *q = Actor_FindByKind(1);
        if (p) {
            g_Save.resumeX = p->position.x;
            g_Save.resumeY = p->position.y;
            g_Save.resumeZ = p->position.z;
            g_Save.resumeYaw = Actor_GetYaw(p);
            g_Save.startFlags |= 1;
        }
        if (q) {
            g_ResumePosX = q->position.x;
            D_08B29654 = q->position.y;
            g_ResumePosZ = q->position.z;
            g_HasResumePoint = 1;
        }
        break;
    case 2:
        g_Save.clearCount++;
        g_Save.clearCount = Clamp(g_Save.clearCount, 0, 9999);
        g_Save.startFlags |= 4;
        Flag_Set(FLAG_GAME_CLEARED, 1);
        Flag_Set(0x7F, 1);
        switch (*((short *)&g_Save.servantParam)) {
        case CHARA_SABER:
            Flag_Set(FLAG_CLEARED_WITH_SABER, 1);
            Var_Set(VAR_SABER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_ARCHER:
            Flag_Set(FLAG_CLEARED_WITH_ARCHER, 1);
            Var_Set(VAR_ARCHER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_CASTER:
            Flag_Set(FLAG_CLEARED_WITH_CASTER, 1);
            Var_Set(VAR_CASTER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_GILGAMESH:
            Flag_Set(FLAG_CLEARED_WITH_GILGAMESH, 1);
            Var_Set(VAR_GILGAMESH_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        }
        if (Flag_Get(0x65))
            Flag_Set(0x77, 1);
        else if (Flag_Get(0x64))
            Flag_Set(0x76, 1);
        if (g_Save.playerProfile == CHARA_MAN)
            Flag_Set(FLAG_CLEARED_AS_MAN, 1);
        else
            Flag_Set(FLAG_CLEARED_AS_WOMAN, 1);
        break;
    }
}
