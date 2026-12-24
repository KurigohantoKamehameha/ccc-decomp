#include "game/actor.h"

extern "C" Actor *Actor_FindByKind(int);

struct Save { char p[0x2C]; int f2C, f30, f34; char q[0x24]; int f5C; char q2[0x4C]; int fAC; char r[0xC16]; short fCC6; char r2[0x1D8]; float fEA0, fEA4, fEA8, fEAC; short fEB0[8]; };
extern "C" {
extern Save g_Save;
extern float g_ResumePosX, D_08B29654, g_ResumePosZ;
extern int g_HasResumePoint;
float Actor_GetYaw(Actor *);
void Flag_Set(int, int);
int Flag_Get(int);
void Var_Set(int, int);
}
inline int Fix(int v) { int r = -1; if (v >= 0) r = v; return r; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void Save_SetResumePoint(int mode, int a, int b)
{
    g_Save.f5C &= ~7;
    g_Save.f30 = Fix(a);
    g_Save.f34 = Fix(b);
    switch (mode) {
    case 0:
        g_Save.fEA0 = 0;
        g_Save.fEA4 = 0;
        g_Save.fEA8 = 0;
        g_Save.fEAC = 0;
        g_ResumePosX = 0;
        D_08B29654 = 0;
        g_ResumePosZ = 0;
        g_HasResumePoint = 0;
        g_Save.f5C |= 2;
        break;
    case 1:
        Actor *p = Actor_FindByKind(0);
        Actor *q = Actor_FindByKind(1);
        if (p) {
            g_Save.fEA0 = p->position.x;
            g_Save.fEA4 = p->position.y;
            g_Save.fEA8 = p->position.z;
            g_Save.fEAC = Actor_GetYaw(p);
            g_Save.f5C |= 1;
        }
        if (q) {
            g_ResumePosX = q->position.x;
            D_08B29654 = q->position.y;
            g_ResumePosZ = q->position.z;
            g_HasResumePoint = 1;
        }
        break;
    case 2:
        g_Save.f2C++;
        g_Save.f2C = Clamp(g_Save.f2C, 0, 9999);
        g_Save.f5C |= 4;
        Flag_Set(0x71, 1);
        Flag_Set(0x7F, 1);
        switch (*g_Save.fEB0) {
        case 0x11:
            Flag_Set(0x72, 1);
            Var_Set(0x5B, g_Save.fCC6);
            break;
        case 0x12:
            Flag_Set(0x73, 1);
            Var_Set(0x5C, g_Save.fCC6);
            break;
        case 0x13:
            Flag_Set(0x74, 1);
            Var_Set(0x5D, g_Save.fCC6);
            break;
        case 0x14:
            Flag_Set(0x75, 1);
            Var_Set(0x5E, g_Save.fCC6);
            break;
        }
        if (Flag_Get(0x65))
            Flag_Set(0x77, 1);
        else if (Flag_Get(0x64))
            Flag_Set(0x76, 1);
        if (g_Save.fAC == 0)
            Flag_Set(0x79, 1);
        else
            Flag_Set(0x7A, 1);
        break;
    }
}
