#include "game/unit_events.h"
#include "game/battle.h"
#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/battle_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"
#include "game/chara_ids.h"
extern "C" {
void *__vec_new(void *, int, int, Script *(*)(Script *));
}

struct Hd {
    int a, b, c, d, e, f, g, h, i;
};

struct Sc : Script {
    Sc() { Script_Init(this); }

    void *operator new(unsigned int n) { return Mem_New(n); }
};

struct Bg {
    char pad0[0x104];
    float f104[3];
};

extern "C" {
void EffectSystem_AddPack(int, int, int);
extern const char s_battle_Script_chr_s_chrAct_dat[1], s_effect_battle_eb_s_efp[1], s_chr_kia_kia_skull_psp_Im[1],
    s_chr_kia_kia_skull_mob[1], s_chr_kia_kia_skull_Imta[1];
}

inline void SetHd(BattleUnit *unit, const Hd *header)
{
    unit->infoRank = header->a;
    unit->houguCond1 = header->b;
    unit->houguJoin1 = header->c;
    unit->houguCond2 = header->d;
    unit->houguJoin2 = header->e;
    unit->houguCond3 = header->f;
    unit->houguValue1 = header->g;
    unit->houguValue2 = header->h;
    unit->houguValue3 = header->i;
}

inline void Mv(BattleUnit *unit, int bit, int v)
{
    int k = unit->side;
    int o = unit->ailmentStacks;
    BattleUnit_ClearAilment(unit);
    unit->ailmentStacks = o;
    unit->ailmentFlags |= bit;
    unit->ailmentKind = 3;
    unit->ailmentTurns = -1;
    unit->ailmentValue = v;
    unit->ailmentSource = k;
}

inline const int &Rf(const int &x)
{
    return x;
}

void BattleUnit_Load(BattleUnit *unit, int id, int a2, int a3, int a4, int a5, int a6)
{
    unit->kind = id;
    unit->charaId = a2;
    int kd;
    if (unit->side == 0)
        kd = 0;
    else if (unit->side == 1)
        kd = 2;
    else if (unit->side == 2)
        kd = 1;
    else if (unit->side == 3)
        kd = 3;
    else
        kd = 4;
    Actor *actor = Chara_LoadModel(0, kd, Rf(unit->kind), -1, Rf(unit->charaId), 0, a3, a4, 0, a5, a6, 0, 0, 0, 0);
    if (actor) {
        unit->actor = actor;
        Chara_LoadAtk((AttackOwner *)actor);
        Chara_LoadMotion(unit->actor);
        if (unit->side < 2)
            unit->role = unit->kind < 0x2F ? 1 : 3;
        else if (unit->side < 4)
            unit->role = 2;
        unit->baseId = Chara_GetBaseId(unit->actor);
        unit->visible = unit->role != 2;
        unit->script = new Sc;
        char buf[0x100];
        sprintf(buf, s_battle_Script_chr_s_chrAct_dat, Chara_GetSlot(CharaId_GetBase(unit->kind)));
        Script_LoadFile(((Script *)unit->script), buf);
        ((Script *)unit->script)->pc = (int *)((Script *)unit->script)->file;
        ((Script *)unit->script)->varCount = 2;
        ((Script *)unit->script)->vars = (int *)Mem_NewArray(((Script *)unit->script)->varCount * 4);
        ((Script *)unit->script)->vars[0] = unit->side;
        unit->actions = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[2]);
        unit->actionTimes = (int)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[3]);
        unit->skills = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[4]);
        unit->items = (int *)(((Script *)unit->script)->base + ((int *)((Script *)unit->script)->base)[5]);
        ((Script *)unit->script)->subCount = 2;
        ((Script *)unit->script)->subs = (Script *)__vec_new(0, ((Script *)unit->script)->subCount, 0xE0, Script_Init);
        for (int i = 0; i < ((Script *)unit->script)->subCount; i++) {
            ((Script *)unit->script)->subs[i].owner = ((Script *)unit->script);
            ((Script *)unit->script)->subs[i].base = ((Script *)unit->script)->base;
        }
        BattleUnit_StartAction(unit, 0);
        Script_Update(((Script *)unit->script), 1);
        if (Chara_GetKind(unit->actor) == 1 || Chara_GetKind(unit->actor) == 2) {
            int x = CharaId_GetResourceIndex(unit->charaId) + 6;
            int *q = ((int *)((Script *)unit->script)->base);
            q = (int *)((char *)q + q[x]);
            if (q) {
                const int *p = q;
                q += 9;
                SetHd(unit, (Hd *)p);
                while (*q != -1) {
                    UnitPattern e;
                    e.f0 = q[0];
                    e.f4 = q[1];
                    e.f8 = q[2];
                    e.commands[0] = q[3];
                    e.rates[0] = q[4];
                    e.commands[1] = q[5];
                    e.rates[1] = q[6];
                    e.commands[2] = q[7];
                    e.rates[2] = q[8];
                    e.commands[3] = q[9];
                    e.rates[3] = q[10];
                    e.commands[4] = q[11];
                    e.rates[4] = q[12];
                    e.commands[5] = q[13];
                    e.rates[5] = q[14];
                    e.cond.a = q[15];
                    e.cond.b = q[16];
                    e.cond.c = q[17];
                    e.cond.d = q[18];
                    e.cond.e = q[19];
                    e.cond.f = q[20];
                    e.cond.g = q[21];
                    e.cond.h = q[22];
                    e.weight = q[23];
                    e.priority = q[24];
                    unit->patterns.push_back(e);
                    q += 25;
                }
            }
        }
        BattleUnit_SetTurnTarget(unit, 1, 1);
        if (unit->side == 1)
            BattleUnit_InitHp(unit);
        BattleUnit_InitMp(unit);
        BattleUnit_ResetWeapons(unit, 0);
        List_ClearNoFail_0899FE98((ListHead *)&unit->files);
        {
            char b2[0x100];
            sprintf(b2, s_effect_battle_eb_s_efp, Chara_GetSlot(unit->kind));
            BattleFilePtr h = (BattleFilePtr)File_Load(b2, 0, 0, -1, 0, 0);
            unit->files.push_back(h);
            EffectSystem_AddPack((int)h, 0, 0);
        }
        Chara_LoadCamBank(unit);
        {
            int n = unit->kind;
            if (n == 0x39 || n == 0x3A || n == 0x3B || n == 0x3C || n == 0x3D) {
                Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
            } else if (n == 0x43 || n == 0x44 || n == 0x45 || n == 0x46 || n == 0x47) {
                Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
            } else if (n == 0x4D || n == 0x4E || n == 0x4F || n == 0x50 || n == 0x51) {
                Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
            } else if (n == 0x35) {
                Actor_SetPos(unit->actor, 0.0f, -0.3f, 0.0f);
            }
        }
        Battle *bt = Battle_Get();
        if (bt) {
            float *pos = 0;
            Bg *g = (Bg *)BgField_Get();
            if (g)
                pos = g->f104;
            if (pos) {
                int x = (int)pos[0], y = (int)pos[1], z = (int)pos[2];
                if (bt->flags & 0x40000) {
                    if (unit->side == 0)
                        Mv(unit, 4, x);
                } else if (bt->flags & 0x80000) {
                    if (unit->side == 0)
                        Mv(unit, 8, y);
                } else if (bt->flags & 0x100000) {
                    if (unit->side == 0 || unit->side == 1)
                        Mv(unit, 0x10, z);
                }
            }
        }
        if (unit->kind == CHARA_KIARA) {
            unit->propVisible = 1;
            BattleUnit_LoadProp(unit, (int)s_chr_kia_kia_skull_psp_Im, (int)s_chr_kia_kia_skull_mob, 0.1f);
            BattleProp_LoadUvAnim((BattleProp *)unit->prop, (int)s_chr_kia_kia_skull_Imta);
            BattleProp_PlayMotion((BattleProp *)unit->prop, 0, 1);
            BattleUnit_CreateEffect((EventState *)unit, 0x335200F, 999, -1, 4, 0x100);
        }
        if (a6 == 2 && unit->kind == CHARA_ROBIN)
            Chara_SetDeathTextures(actor->textures, 1);
    }
}
