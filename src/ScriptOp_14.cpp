#include "game/vec.h"
#include "game/script.h"
typedef struct Sub7C { char p[8]; int f8; } Sub7C;
typedef struct Obj1128 { char p[0x7C]; Sub7C *f7C; } Obj1128;
typedef struct Unit { int f0; struct Unit *f4; struct Unit *f8; char pC[4]; void *f10; int f14; char p18[0x30 - 0x18]; Vec3WA f30; char p40[0xD0 - 0x40]; Vec3WA fD0; char pE0[0x10C - 0xE0]; unsigned int f10C; char p110[0x1128 - 0x110]; Obj1128 *f1128; } Unit;
typedef struct Side { char p[0xD0]; int fD0; char rest[0x10C - 0xD4]; } Side;
typedef struct Battle { char p[0xF4]; Unit *units[4]; Side sides[2]; } Battle;
typedef struct { char p[0x14]; int f14; } Actor;
extern void *g_Camera;
extern char D_08A1ED28[1], D_08A1ED3C[1];
extern "C" unsigned int strlen(const char *s);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int sprintf(char *b, const char *f, ...);
extern "C" int rand(void);
extern "C" Battle *Battle_Get(void);
extern "C" void BattleUnit_SetState(Unit *u, int a, int b);
extern "C" int BattleUnit_IsStateDone(Unit *u);
extern "C" void BattleUnit_SetTurnTarget(Unit *u, int a, unsigned char b);
extern "C" void BattleUnit_StartTurn(Unit *u, int a, unsigned char b, int c);
extern "C" int BattleUnit_IsTurning(Unit *u);
extern "C" void BattleUnit_QueueHit(Unit *u, int a, int b, int c, int d, int e, int f, int g, int h);
extern "C" void BattleUnit_StartFade(Unit *u, unsigned char a, int b);
extern "C" void BattleUnit_StartFadeOnDeath(Unit *u, unsigned char a, int b);
extern "C" void BattleUnit_QueueShot(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_StartShot(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueShow(Unit *u, int a, unsigned char b, int c, int d);
extern "C" void BattleUnit_Show(Unit *u, unsigned char a, int b, int c);
extern "C" void BattleUnit_QueueFreeze(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_StartFreeze(Unit *u, int a, int b);
extern "C" void BattleUnit_QueueShake(Unit *u, int a, int b, int c, float f, float g, int d);
extern "C" void BattleUnit_StartShake(Unit *u, int a, int b, float f, float g, int c);
extern "C" void BattleUnit_QueueSlow(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_StartSlow(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueEffect(Unit *u, int a, int b, int c, int d, int e, int f, int g);
extern "C" void BattleUnit_StartEffect(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_QueueSkillHit(Unit *u, int a, int b, int c, int d, int e, int f, unsigned char g);
extern "C" void BattleUnit_QueueRoll(Unit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_StartRoll(Unit *u, float f, int a, int b);
extern "C" void BattleUnit_QueueFov(Unit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_StartFov(Unit *u, float f, int a, int b);
extern "C" void Actor_SetHands(int a, int b, int c, int d);
extern "C" void Actor_ShowWeapon(int a, int b, int c);
extern "C" void Actor_SelectFace(int a, int b);
extern "C" void Actor_SetBlinkMode(int a, int b);
extern "C" void BattleUnit_QueueHands(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueWeapon(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueFace(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueBlink(Unit *u, int a, int b, int c);
extern "C" int Battle_GetChain(Battle *b);
extern "C" void BattleUnit_QueueDamageNumber(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_ShowDamageNumber(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueField(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_ChangeField(Unit *u, int a, int b);
extern "C" void BattleUnit_QueueScreenFade(Unit *u, int a, int b, int c, int d, int e, int f);
extern "C" void BattleUnit_StartScreenFade(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_RequestHougu(Unit *u);
extern "C" int BattleUnit_UpdateHouguLoad(Unit *u);
extern "C" void BattleUnit_ReleaseHougu(Unit *u);
extern "C" void BattleUnit_QueueHold(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_Hold(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueFieldFade(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_StartFieldFade(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueFade(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_FadeIf(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueActionVoice(Unit *u, int a, int b, int c);
extern "C" void BattleUnit_ActionVoiceIf(Unit *u, int a, int b);
extern "C" void BattleUnit_PlayVoice(Unit *u, int a, int b);
extern "C" void BattleUnit_QueueMove(Unit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void BattleUnit_MoveTo(Unit *u, int a, int b, int c, float f, float g, float h);
extern "C" int func_08843B1C(Unit *u);
extern "C" void BattleUnit_QueueNear(Unit *u, int a, float f, int b);
extern "C" void BattleUnit_QueueFar(Unit *u, int a, float f, int b);
extern "C" void BattleUnit_SetZoom(Unit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_QueueZoom(Unit *u, int a, int b, float f, int c, int d);
extern "C" void BattleUnit_SetShift(Unit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueShift(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_SetBloom(Unit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_QueueBloom(Unit *u, int a, int b, int c, int d, int e, int f);
extern "C" void BattleUnit_QueueEffectAt(Unit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void BattleUnit_StartEffectAt(Unit *u, int a, int b, int c, float f, float g, float h);
extern "C" void Actor_ShowShape(int a, int *name, int b);
extern "C" void BattleUnit_PlayMotion(Unit *u, int a, int b);
extern "C" int BattleUnit_IsMotionDone(Unit *u);
extern "C" void GameCamera_SetShotBlend(void *c, int a, int b, float f);
extern "C" void GameCamera_ClearShotBlends(void *c);
extern "C" void BattleUnit_QueueText(Unit *u, int a, int *name, int b, int c);
extern "C" char *Chara_GetSlot(int a);
extern "C" void BattleUnit_LoadPropPair(Unit *u, char *a, char *b);
extern "C" void BattleUnit_DeleteProp(Unit *u);
extern "C" void BattleProp_PlayMotion(void *o, int a, unsigned char b);
extern "C" void BattleProp_SetMotionFlag(void *o, unsigned char a);
extern "C" int BattleProp_IsMotionDone(void *o);
extern "C" void BattleProp_SetVisible(void *o, unsigned char a);
extern "C" void BattleUnit_QueuePropShow(Unit *u, int a, unsigned char b, int c, int d);
extern "C" void BattleUnit_ShowProp(Unit *u, unsigned char a, int b, int c);
extern "C" void BattleUnit_DeleteEffectById(Unit *u, int a);
extern "C" void BattleUnit_QueueEffectDelete(Unit *u, int a, int b, int c, int d);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
#define F(k) (((float *)s->pc)[k])
inline Unit *UnitAt(Battle *b, int i) { if (i < 0 || i > 3) return 0; Unit **t = b->units; t += i; return *t; }
extern "C" int *ScriptOp_14(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int *g;
    int idx = s->owner->vars ? *s->owner->vars : 0;
    Unit *u = 0;
    Battle *bt = Battle_Get();
    if (bt) u = UnitAt(bt, idx);
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        u->f30 = v;
        s->pc += 4;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_SetState(u, *a, 0);
        break;
    case 2:
        if (!BattleUnit_IsStateDone(u)) return 0;
        s->pc += 1;
        break;
    case 3:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_SetTurnTarget(u, *a, *b != 0);
        break;
    case 4: {
        int *p = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = p;
        BattleUnit_StartTurn(u, *a, *b != 0, *p);
        s->pc += 1;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        u->fD0 = v;
        s->pc += 4;
        break;
    }
    case 6:
        if (BattleUnit_IsTurning(u)) return 0;
        s->pc += 1;
        break;
    case 10: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        int x7 = Script_Arg(s, s->pc[7]);
        BattleUnit_QueueHit(u, x1, x2, x3, x4, x5, x6, x7, Script_Arg(s, s->pc[8]));
        s->pc += 9;
        break;
    }
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        int ol2282 = *a;
        u->f10C |= ol2282;
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_StartFade(u, 1, *a);
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_StartFade(u, 0, *a);
        break;
    case 14:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_StartFadeOnDeath(u, 0, *a);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueShot(u, *a, *b, *c, *d, 0);
        break;
    case 31:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_StartShot(u, *a, *b, 0, 0);
        break;
    case 32:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueShow(u, *a, 0 != *b, *c, *d);
        break;
    case 33:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int ol65806 = *a;
        BattleUnit_Show(u, 0 != ol65806, *b, 0);
        break;
    case 34:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        BattleUnit_QueueFreeze(u, *a, *b, *c);
        break;
    case 35:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_StartFreeze(u, *a, 0);
        break;
    case 36:
        BattleUnit_QueueShake(u, s->pc[1], s->pc[2], s->pc[3], F(4), F(5), s->pc[6]);
        s->pc += 7;
        break;
    case 37:
        BattleUnit_StartShake(u, s->pc[1], s->pc[2], F(3), F(4), s->pc[5]);
        s->pc += 6;
        break;
    case 38:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueSlow(u, *a, *b, *c, *d);
        break;
    case 39:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_StartSlow(u, *a, *b, 0);
        break;
    case 40:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        s->pc = Script_ReadOperand(s, s->pc, &f);
        s->pc = Script_ReadOperand(s, s->pc, &g);
        BattleUnit_QueueEffect(u, *a, *b, *c, *d, *e, *f, *g);
        break;
    case 41:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        if (*e == 0) BattleUnit_StartEffect(u, *a, *b, *c, *d, 0);
        else if (*e == 1 && u->f4) BattleUnit_StartEffect(u->f4, *a, *b, *c, *d, 0);
        else if (*e == 2 && u->f8) BattleUnit_StartEffect(u->f8, *a, *b, *c, *d, 0);
        break;
    case 170:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*b == 0) {
            BattleUnit_DeleteEffectById(u, *a);
        }
        else if (1 == *b && u->f4) BattleUnit_DeleteEffectById(u->f4, *a);
        else if (*b == 2 && u->f8) BattleUnit_DeleteEffectById(u->f8, *a);
        break;
    case 171:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueEffectDelete(u, *a, *b, *c, *d);
        break;
    case 42: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        int x7 = Script_Arg(s, s->pc[7]);
        BattleUnit_QueueSkillHit(u, x1, x2, x3, x4, x5, x6, x7 != 0);
        s->pc += 8;
        break;
    }
    case 43:
        s->pc += 1;
        break;
    case 44:
        BattleUnit_QueueRoll(u, s->pc[1], F(2), s->pc[3], s->pc[4]);
        s->pc += 5;
        break;
    case 45:
        BattleUnit_StartRoll(u, F(1), s->pc[2], 0);
        s->pc += 3;
        break;
    case 46:
        BattleUnit_QueueFov(u, s->pc[1], F(2), s->pc[3], s->pc[4]);
        s->pc += 5;
        break;
    case 47:
        BattleUnit_StartFov(u, F(1), s->pc[2], 0);
        s->pc += 3;
        break;
    case 50:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Actor_SetHands(u->f0, *a, *b, 0);
        break;
    case 51:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Actor_ShowWeapon(u->f0, *a, *b);
        break;
    case 52:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Actor_SelectFace(u->f0, *a);
        break;
    case 53:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Actor_SetBlinkMode(u->f0, *a);
        break;
    case 54:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueHands(u, *a, *b, *c, *d);
        break;
    case 55:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueWeapon(u, *a, *b, *c, *d);
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        BattleUnit_QueueFace(u, *a, *b, *c);
        break;
    case 57:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        int ol88719 = *a;
        BattleUnit_QueueBlink(u, ol88719, *b, *c);
        break;
    case 58:
        if (bt) s->res2 = Battle_GetChain(bt);
        s->pc += 1;
        break;
    case 59:
        if (bt != 0) {
            int v = 0;
            bool neg;
            if (u->f14 < 2) {
                Side *sd = bt->sides;
                v = sd[u->f14].fD0;
            }
            v = v - 1;
            neg = v < 0;
            if (neg) v = 0;
            s->res2 = v % 3;
        } else {
            s->res2 = 0;
        }
        s->pc += 1;
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueShot(u, *a, *b, *c, *d, 1);
        break;
    case 61:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_StartShot(u, *a, *b, 0, 1);
        break;
    case 62: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        BattleUnit_QueueDamageNumber(u, x1, x2, x3, x4, x5);
        s->pc += 6;
        break;
    }
    case 63: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        BattleUnit_ShowDamageNumber(u, x1, x2, x3, 0);
        s->pc += 4;
        break;
    }
    case 64: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        BattleUnit_QueueField(u, x1, x2, x3);
        s->pc += 4;
        break;
    }
    case 65:
        BattleUnit_ChangeField(u, Script_Arg(s, s->pc[1]), 0);
        s->pc += 2;
        break;
    case 66: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        BattleUnit_QueueScreenFade(u, x1, x2, x3, x4, x5, x6);
        s->pc += 7;
        break;
    }
    case 67: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        BattleUnit_StartScreenFade(u, x1, x2, x3, x4, 0);
        s->pc += 5;
        break;
    }
    case 68:
        BattleUnit_RequestHougu(u);
        s->pc += 1;
        break;
    case 69:
        if (!BattleUnit_UpdateHouguLoad(u)) return 0;
        s->pc += 1;
        break;
    case 70:
        BattleUnit_ReleaseHougu(u);
        s->pc += 1;
        break;
    case 71:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueHold(u, *a, *b, *c, *d);
        break;
    case 72:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_Hold(u, *a, *b, 0);
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueFieldFade(u, *a, *c, *b, *d);
        break;
    case 74:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_StartFieldFade(u, *b, *a, 0);
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueueFade(u, *a, *c, *b, *d);
        break;
    case 76:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_FadeIf(u, *a, *b, 0);
        break;
    case 77:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        BattleUnit_QueueActionVoice(u, *a, *b, *c);
        break;
    case 78:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_ActionVoiceIf(u, *a, 0);
        break;
    case 79:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        BattleUnit_PlayVoice(u, *a, 0);
        break;
    case 80: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        float f0;
        f0 = F(4);
        float f1 = F(5);
        float f2 = F(6);
        int x4 = Script_Arg(s, s->pc[7]);
        BattleUnit_QueueMove(u, x1, x2, x3, x4, f0, f1, f2);
        s->pc += 8;
        break;
    }
    case 81: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        BattleUnit_MoveTo(u, x1, x2, 0, F(3), F(4), F(5));
        s->pc += 6;
        break;
    }
    case 82:
        if (u->f1128->f7C->f8 != 0) return 0;
        s->pc += 1;
        break;
    case 83:
        s->res2 = func_08843B1C(u);
        s->pc += 1;
        break;
    case 84:
        BattleUnit_QueueNear(u, s->pc[1], F(2), s->pc[3]);
        s->pc += 4;
        break;
    case 85:
        BattleUnit_QueueFar(u, s->pc[1], F(2), s->pc[3]);
        s->pc += 4;
        break;
    case 86:
        BattleUnit_SetZoom(u, s->pc[1], F(2), s->pc[3], 0);
        s->pc += 4;
        break;
    case 87:
        BattleUnit_QueueZoom(u, s->pc[1], s->pc[2], F(3), s->pc[4], s->pc[5]);
        s->pc += 6;
        break;
    case 88:
        BattleUnit_SetShift(u, s->pc[1], s->pc[2], s->pc[3], 0);
        s->pc += 4;
        break;
    case 89:
        BattleUnit_QueueShift(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], s->pc[5]);
        s->pc += 6;
        break;
    case 90:
        BattleUnit_SetBloom(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], 0);
        s->pc += 5;
        break;
    case 91:
        BattleUnit_QueueBloom(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], s->pc[5], s->pc[6]);
        s->pc += 7;
        break;
    case 92:
        BattleUnit_QueueEffectAt(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], F(5), F(6), F(7));
        s->pc += 8;
        break;
    case 93:
        BattleUnit_StartEffectAt(u, s->pc[1], s->pc[2], 0, F(3), F(4), F(5));
        s->pc += 6;
        break;
    case 94: {
        int x = s->pc[2];
        int k = s->pc[1];
        int *str = s->pc + 3;
        int act = 0;
        if (k == 0) act = u->f0;
        else if (k == 1 && u->f4) act = u->f4->f0;
        else if (k == 2 && u->f8) act = u->f8->f0;
        if (act != 0) Actor_ShowShape(act, str, x);
        s->pc += 2;
        {
            int *q = s->pc;
            int n = strlen(s->str + 4) + 1;
            s->pc = q + ((n + 3) & ~3) / 4;
        }
        s->pc += 1;
        break;
    }
    case 95: {
        int k = s->pc[1];
        int x = s->pc[2];
        int y = s->pc[3];
        Unit *t = 0;
        if (k == 0) t = u;
        else if (k == 1 && u->f4) t = u->f4;
        else if (k == 2 && u->f8) t = u->f8;
        if (t != 0) BattleUnit_PlayMotion(t, x, y);
        s->pc += 4;
        break;
    }
    case 96: {
        int k = s->pc[1];
        s->pc++;
        Unit *t = 0;
        if (!k) t = u;
        else if (k == 1 && u->f4) t = u->f4;
        else if (k == 2 && u->f8) t = u->f8;
        int ok = 0;
        if (t && BattleUnit_IsMotionDone(u)) ok = 1;
        if (!ok) return 0;
        s->pc++;
        break;
    }
    case 97:
        {
            int x = s->pc[1];
            int y = s->pc[2];
            void *g = g_Camera;
            float value = F(3);
            if (g) GameCamera_SetShotBlend(g, x, y, value);
        }
        s->pc = s->pc + 4;
        break;
    case 98:
        if (g_Camera) GameCamera_ClearShotBlends(g_Camera);
        s->pc += 1;
        break;
    case 99: {
        int *p;
        int n;
        BattleUnit_QueueText(u, s->pc[1], s->pc + 2, s->pc[3], s->pc[4]);
        p = s->pc;
        n = strlen((const char *)(p + 2)) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 4 * sizeof(int)));
        break;
    }
    case 150:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int pad[2];
            Rng r;
            s->res2 = r.next() % *a;
        }
        break;
    case 151:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_SetState(u, *a, *b);
        break;
    case 152:
        if (u->f0 != 0) {
            char *anm;
            anm = 0;
            anm = 0;
            anm = Chara_GetSlot(((Actor *)u->f0)->f14);
            if (anm) {
                char b1[64];
                char b2[64];
                memset(b1, 0, 0x40);
                sprintf(b1, D_08A1ED28, anm);
                memset(b2, 0, 0x40);
                sprintf(b2, D_08A1ED3C, anm);
                BattleUnit_LoadPropPair(u, b1, b2);
            }
        }
        s->pc = 2 + s->pc;
        break;
    case 153:
        BattleUnit_DeleteProp(u);
        s->pc += 1;
        break;
    case 154:
        {
            int x = s->pc[1];
            int y = s->pc[2];
            void *g = u->f10;
            if (g != 0) BattleProp_PlayMotion(g, x, 0 == y);
        }
        s->pc = s->pc + 3;
        break;
    case 155:
        {
            void *g = u->f10;
            int f = s->pc[1];
            if (g) BattleProp_SetMotionFlag(g, f != 0);
        }
        s->pc = s->pc + 2;
        break;
    case 156: {
        int v = 0;
        if (u->f10 != 0) v = BattleProp_IsMotionDone(u->f10);
        s->res2 = s->res = v != 0;
        s->pc += 1;
        break;
    }
    case 160:
        {
            int f = s->pc[1];
            void *g = u->f10;
            if (g) BattleProp_SetVisible(g, f != 0);
        }
        s->pc += 2;
        break;
    case 161:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        BattleUnit_QueuePropShow(u, *a, *b != 0, *c, *d);
        break;
    case 162:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BattleUnit_ShowProp(u, *a != 0, *b, 0);
        break;
    }
    return s->pc;
}
