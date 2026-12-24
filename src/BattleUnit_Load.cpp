#include "game/unit_events.h"
#include "game/battle.h"
#include "game/actor.h"
#include "game/script.h"
extern "C" { void *Mem_NewArray(int); void *__vec_new(void *, int, int, Script *(*)(Script *));  }
struct Hd { int a, b, c, d, e, f, g, h, i; };
struct Sc : Script { Sc() { Script_Init(this); } void *operator new(unsigned int n) { return Mem_New(n); } };


struct Bg { char pad0[0x104]; float f104[3]; };
extern "C" { Actor *Chara_LoadModel(int, int, int, int, int, bool, int, int, int, int, int, bool, bool, bool, bool); void Chara_LoadAtk(Actor *); void Chara_LoadMotion(Actor *); int Chara_GetBaseId(Actor *); int CharaId_GetBase(int); int Chara_GetSlot(int); int sprintf(char *, const char *, ...);  void BattleUnit_StartAction(BattleUnit *, int);  int Chara_GetKind(Actor *); int CharaId_GetResourceIndex(int); void BattleUnit_SetTurnTarget(BattleUnit *, int, int); void BattleUnit_InitHp(BattleUnit *); void BattleUnit_InitMp(BattleUnit *); void BattleUnit_ResetWeapons(BattleUnit *, int); void List_ClearNoFail_0899FE98(List<BattleFilePtr> *); int File_Load(const char *, int, int, int, int, int); void EffectSystem_AddPack(int, int, int); void Chara_LoadCamBank(BattleUnit *); void Actor_SetPos(Actor *, float, float, float); Bg *BgField_Get(void); void BattleUnit_ClearAilment(BattleUnit *); void BattleUnit_LoadProp(BattleUnit *, float, const char *, const char *); void BattleProp_LoadUvAnim(int, const char *); void BattleProp_PlayMotion(int, int, int); void BattleUnit_CreateEffect(BattleUnit *, int, int, int, int, int); void Chara_SetDeathTextures(void *, int);
extern const char s_battle_Script_chr_s_chrAct_dat[1], s_effect_battle_eb_s_efp[1], s_chr_kia_kia_skull_psp_Im[1], s_chr_kia_kia_skull_mob[1], s_chr_kia_kia_skull_Imta[1]; }
inline void SetHd(BattleUnit *s, const Hd *p) { s->f11B0 = p->a; s->f11B4 = p->b; s->f11B8 = p->c; s->f11BC = p->d; s->f11C0 = p->e; s->f11C4 = p->f; s->f11C8 = p->g; s->f11CC = p->h; s->f11D0 = p->i; }
inline void Mv(BattleUnit *s, int bit, int v) { int k = s->side; int o = s->ailmentStacks; BattleUnit_ClearAilment(s); s->ailmentStacks = o; s->ailmentFlags |= bit; s->ailmentKind = 3; s->ailmentTurns = -1; s->ailmentValue = v; s->ailmentSource = k; }
inline const int &Rf(const int &x) { return x; }
extern "C" void BattleUnit_Load(BattleUnit *s, int id, int a2, int a3, int a4, int a5, int a6)
{
    s->kind = id; s->charaId = a2;
    int kd;
        if (s->side == 0) kd = 0; else if (s->side == 1) kd = 2; else if (s->side == 2) kd = 1; else if (s->side == 3) kd = 3; else kd = 4; Actor *m = Chara_LoadModel(0, kd, Rf(s->kind), -1, Rf(s->charaId), 0, a3, a4, 0, a5, a6, 0, 0, 0, 0);
    if (m) {
        s->actor = m; Chara_LoadAtk(m); Chara_LoadMotion(s->actor);
        if (s->side < 2) s->f20 = s->kind < 0x2F ? 1 : 3; else if (s->side < 4) s->f20 = 2;
        s->f24 = Chara_GetBaseId(s->actor);
        s->visible = s->f20 != 2;
        s->script = new Sc;
        char buf[0x100];
        sprintf(buf, s_battle_Script_chr_s_chrAct_dat, Chara_GetSlot(CharaId_GetBase(s->kind)));
        Script_LoadFile(((Script *)s->script), buf);
        ((Script *)s->script)->pc = (int *)((Script *)s->script)->file;
        ((Script *)s->script)->varCount = 2;
        ((Script *)s->script)->vars = (int *)Mem_NewArray(((Script *)s->script)->varCount * 4);
        ((Script *)s->script)->vars[0] = s->side;
        s->actions = (int *)(((Script *)s->script)->base + ((int *)((Script *)s->script)->base)[2]);
        s->f1138 = (int)(((Script *)s->script)->base + ((int *)((Script *)s->script)->base)[3]);
        s->skills = (int *)(((Script *)s->script)->base + ((int *)((Script *)s->script)->base)[4]);
        s->items = (int *)(((Script *)s->script)->base + ((int *)((Script *)s->script)->base)[5]);
        ((Script *)s->script)->subCount = 2;
        ((Script *)s->script)->subs = (Script *)__vec_new(0, ((Script *)s->script)->subCount, 0xE0, Script_Init);
        for (int i = 0; i < ((Script *)s->script)->subCount; i++) { ((Script *)s->script)->subs[i].owner = ((Script *)s->script); ((Script *)s->script)->subs[i].base = ((Script *)s->script)->base; }
        BattleUnit_StartAction(s, 0); Script_Update(((Script *)s->script), 1);
        if (Chara_GetKind(s->actor) == 1 || Chara_GetKind(s->actor) == 2) {
            int x = CharaId_GetResourceIndex(s->charaId) + 6;
            int *q = ((int *)((Script *)s->script)->base); q = (int *)((char *)q + q[x]);
            if (q) {
                const int *p = q; q += 9; SetHd(s, (Hd *)p);
                while (*q != -1) {
                    UnitPattern e;
                    e.f0 = q[0]; e.f4 = q[1]; e.f8 = q[2];
                    e.commands[0] = q[3]; e.rates[0] = q[4]; e.commands[1] = q[5]; e.rates[1] = q[6]; e.commands[2] = q[7]; e.rates[2] = q[8]; e.commands[3] = q[9]; e.rates[3] = q[10]; e.commands[4] = q[11]; e.rates[4] = q[12]; e.commands[5] = q[13]; e.rates[5] = q[14];
                    e.cond.a = q[15]; e.cond.b = q[16]; e.cond.c = q[17]; e.cond.d = q[18]; e.cond.e = q[19]; e.cond.f = q[20]; e.cond.g = q[21]; e.cond.h = q[22]; e.weight = q[23]; e.priority = q[24];
                    s->patterns.push_back(e);
                    q += 25;
                }
            }
        }
        BattleUnit_SetTurnTarget(s, 1, 1);
        if (s->side == 1) BattleUnit_InitHp(s);
        BattleUnit_InitMp(s); BattleUnit_ResetWeapons(s, 0); List_ClearNoFail_0899FE98(&s->files);
        { char b2[0x100];
        sprintf(b2, s_effect_battle_eb_s_efp, Chara_GetSlot(s->kind));
        BattleFilePtr h = (BattleFilePtr)File_Load(b2, 0, 0, -1, 0, 0); s->files.push_back(h); EffectSystem_AddPack((int)h, 0, 0); } Chara_LoadCamBank(s);
        { int n = s->kind; if (n == 0x39 || n == 0x3A || n == 0x3B || n == 0x3C || n == 0x3D) { Actor_SetPos(s->actor, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x43 || n == 0x44 || n == 0x45 || n == 0x46 || n == 0x47) { Actor_SetPos(s->actor, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x4D || n == 0x4E || n == 0x4F || n == 0x50 || n == 0x51) { Actor_SetPos(s->actor, 0.0f, -0.3f, 0.0f); }
        else if (n == 0x35) { Actor_SetPos(s->actor, 0.0f, -0.3f, 0.0f); }
         }
Battle *bt = Battle_Get();
        if (bt) {
            float *pos = 0; Bg *g = BgField_Get(); if (g) pos = g->f104;
            if (pos) {
                int x = (int)pos[0], y = (int)pos[1], z = (int)pos[2];
                if (bt->flags & 0x40000) { if (s->side == 0) Mv(s, 4, x); }
                else if (bt->flags & 0x80000) { if (s->side == 0) Mv(s, 8, y); }
                else if (bt->flags & 0x100000) { if (s->side == 0 || s->side == 1) Mv(s, 0x10, z); }
            }
        }
        if (s->kind == 0x28) { s->propVisible = 1; BattleUnit_LoadProp(s, 0.1f, s_chr_kia_kia_skull_psp_Im, s_chr_kia_kia_skull_mob); BattleProp_LoadUvAnim(s->prop, s_chr_kia_kia_skull_Imta); BattleProp_PlayMotion(s->prop, 0, 1); BattleUnit_CreateEffect(s, 0x335200F, 999, -1, 4, 0x100); }
        if (a6 == 2 && s->kind == 0x18) Chara_SetDeathTextures(m->textures, 1);
    }
}
