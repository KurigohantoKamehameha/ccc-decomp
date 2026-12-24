#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/actor_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/sound_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/libc_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/chara_ids.h"

struct A {
    char p[0x8DC];
    int model;
};

struct BattleUnitView : BattleUnit {
    int Id() const { return kind; }
};

extern "C" {
extern const char s_chr_s_0004_mob[1], s_chr_s_0004_1d_mob[1], s_effect_battle_eb_sp_s_efp[1],
    s_battle_interface_s_hougu_dat[1], s_battle_interface_s_hougu_mob[1], s_battle_interface_s_0001_txb[1];
int Pak_PendingCount(void);
int Chara_GetSlot(int);
int MotionPak_Load(const char *, int);
void EffectSystem_AddPack(void *, int, int);

int BattleUnit_UpdateHouguLoad(BattleUnit *unit)
{
    char buf[0x100];
    if (((BattleUnitView *)unit)->active)
        return Sound_GetAt3State(1) != 1;
    if (!Pak_PendingCount()) {
        BattleEffect_LoadHouguFields();
        int n = -1;
        if (((A *)((BattleUnitView *)unit)->actor))
            n = Actor_GetVariant((Actor *)((A *)((BattleUnitView *)unit)->actor));
        int id = ((BattleUnitView *)unit)->Id();
        if (((BattleUnitView *)unit)->kind == CHARA_CASTER_3) {
            id = 0x13;
            n = 1;
        } else if (((BattleUnitView *)unit)->kind == CHARA_ARCHER_3) {
            id = 0x12;
            n = 1;
        }
        if (n < 0)
            sprintf(buf, s_chr_s_0004_mob, Chara_GetSlot(id));
        else
            sprintf(buf, s_chr_s_0004_1d_mob, Chara_GetSlot(id), n);
        int h = MotionPak_Load(buf, 0);
        MotionSet_SetPak((MotionSet *)(((A *)((BattleUnitView *)unit)->actor)->model), 3, h);
        sprintf(buf, s_effect_battle_eb_sp_s_efp, Chara_GetSlot(id));
        void *p = (void *)(((BattleUnitView *)unit)->houguPack = (int)ObjFile_FindDataByName(buf, 0, 0));
        if (p)
            EffectSystem_AddPack(p, 0, 0);
        if (((BattleUnitView *)unit)->kind == CHARA_ARCHER || ((BattleUnitView *)unit)->kind == CHARA_ARCHER_3) {
            sprintf(buf, s_battle_interface_s_hougu_dat, Chara_GetSlot(id));
            LayoutRes_Load(buf, 0x7D9, (void *)1);
            sprintf(buf, s_battle_interface_s_hougu_mob, Chara_GetSlot(id));
            ResTable_Add(buf, 0x7D1);
            sprintf(buf, s_battle_interface_s_0001_txb, Chara_GetSlot(id));
            TexBank_Load(buf, 0x1F7, 0);
            Layout_Setup((Layout *)(((BattleUnitView *)unit)->layout), 0x7D9, 0x7D1, 0x1F7, 1, 1);
        }
        int k = CharaId_GetHouguMotion(((BattleUnitView *)unit)->kind);
        if (k == -1)
            return 1;
        BattleUnit_PlayVoice((BattleUnitView *)unit, k, 0);
        ((BattleUnitView *)unit)->active = 1;
    }
    return 0;
}
}
