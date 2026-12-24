#include "game/battle_unit.h"
#include "game/layout.h"

struct A { char p[0x8DC]; int model; };

struct BattleUnitView : BattleUnit {
    int Id() const { return kind; }
};

extern "C" int Actor_GetVariant(struct A *);
extern "C" {
extern const char s_chr_s_0004_mob[1], s_chr_s_0004_1d_mob[1], s_effect_battle_eb_sp_s_efp[1], s_battle_interface_s_hougu_dat[1], s_battle_interface_s_hougu_mob[1], s_battle_interface_s_0001_txb[1];
int Sound_GetAt3State(bool);
int Pak_PendingCount(void);
void BattleEffect_LoadHouguFields(void);
int Actor_GetVariant(struct A *);
int Chara_GetSlot(int);
int sprintf(char *, const char *, ...);
int MotionPak_Load(const char *, int);
void MotionSet_SetPak(int, int, int);
void *ObjFile_FindDataByName(const char *, int, int);
void EffectSystem_AddPack(void *, int, int);
void LayoutRes_Load(const char *, int, bool);
void ResTable_Add(const char *, int);
void TexBank_Load(const char *, int, int);
void Layout_Setup(void *, int, int, int, bool, bool);
int CharaId_GetHouguMotion(int);
void BattleUnit_PlayVoice(BattleUnitView *, int, int);
int BattleUnit_UpdateHouguLoad(BattleUnitView *unit)
{
    char buf[0x100];
    if (unit->active)
        return Sound_GetAt3State(1) != 1;
    if (!Pak_PendingCount()) {
        BattleEffect_LoadHouguFields();
        int n = -1;
        if (((A *)unit->actor))
            n = Actor_GetVariant(((A *)unit->actor));
        int id = unit->Id();
        if (unit->kind == 0x2D) {
            id = 0x13;
            n = 1;
        } else if (unit->kind == 0x21) {
            id = 0x12;
            n = 1;
        }
        if (n < 0)
            sprintf(buf, s_chr_s_0004_mob, Chara_GetSlot(id));
        else
            sprintf(buf, s_chr_s_0004_1d_mob, Chara_GetSlot(id), n);
        int h = MotionPak_Load(buf, 0);
        MotionSet_SetPak(((A *)unit->actor)->model, 3, h);
        sprintf(buf, s_effect_battle_eb_sp_s_efp, Chara_GetSlot(id));
        void *p = (void *)(unit->houguPack = (int)ObjFile_FindDataByName(buf, 0, 0));
        if (p)
            EffectSystem_AddPack(p, 0, 0);
        if (unit->kind == 0x12 || unit->kind == 0x21) {
            sprintf(buf, s_battle_interface_s_hougu_dat, Chara_GetSlot(id));
            LayoutRes_Load(buf, 0x7D9, 1);
            sprintf(buf, s_battle_interface_s_hougu_mob, Chara_GetSlot(id));
            ResTable_Add(buf, 0x7D1);
            sprintf(buf, s_battle_interface_s_0001_txb, Chara_GetSlot(id));
            TexBank_Load(buf, 0x1F7, 0);
            Layout_Setup(unit->layout, 0x7D9, 0x7D1, 0x1F7, 1, 1);
        }
        int k = CharaId_GetHouguMotion(unit->kind);
        if (k == -1)
            return 1;
        BattleUnit_PlayVoice(unit, k, 0);
        unit->active = 1;
    }
    return 0;
}
}
