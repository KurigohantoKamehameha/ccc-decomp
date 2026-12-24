#include "game/actor.h"
#include "game/save.h"

extern "C" Actor *Actor_FindByKind(int);

extern "C" {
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
        Flag_Set(0x71, 1);
        Flag_Set(0x7F, 1);
        switch (*((short *)&g_Save.servantParam)) {
        case 0x11:
            Flag_Set(0x72, 1);
            Var_Set(0x5B, g_Save.servantLevel);
            break;
        case 0x12:
            Flag_Set(0x73, 1);
            Var_Set(0x5C, g_Save.servantLevel);
            break;
        case 0x13:
            Flag_Set(0x74, 1);
            Var_Set(0x5D, g_Save.servantLevel);
            break;
        case 0x14:
            Flag_Set(0x75, 1);
            Var_Set(0x5E, g_Save.servantLevel);
            break;
        }
        if (Flag_Get(0x65))
            Flag_Set(0x77, 1);
        else if (Flag_Get(0x64))
            Flag_Set(0x76, 1);
        if (g_Save.playerProfile == 0)
            Flag_Set(0x79, 1);
        else
            Flag_Set(0x7A, 1);
        break;
    }
}
