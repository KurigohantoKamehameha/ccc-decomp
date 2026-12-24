#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/motion_set.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"

extern "C" {

void BattleUnit_ReleaseHougu(BattleUnit *unit)
{
    if (((MotionSet *)unit->actor->motionSet)->paks[3]) {
        MotionPak_Release((MotionPak *)(((MotionSet *)unit->actor->motionSet)->paks[3]));
        MotionSet_SetPak(((MotionSet *)unit->actor->motionSet), 3, 0);
        ((MotionSet *)unit->actor->motionSet)->paks[3] = 0;
    }
    if (unit->houguPack) {
        BattleUnit_DeleteEffects((EventState *)unit, 1);
        EffectSystem_RemovePack((int)((void *)unit->houguPack));
        File_Free((void *)unit->houguPack);
        unit->houguPack = 0;
    }
    if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) {
        Layout_Release((Layout *)unit->layout);
        TexBank_Free(0x1F7);
        ResTable_Remove(0x7D1);
        LayoutRes_Unload(0x7D9);
        Sound_StopVoice((Sound *)g_Sound, 1, 0);
    }
    ObjFile_ReleaseByFlags(0x200, 0);
    Actor *actor = unit->actor;
    unit->active = 0;
    Model *model = &actor->model;
    model->motion = 0;
    model->nextMotion = 0;
}
}
