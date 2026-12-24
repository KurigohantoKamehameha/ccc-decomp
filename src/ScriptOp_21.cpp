#include "game/funcs.h"
#include "game/script.h"

extern "C" {
typedef struct Cell
{
    float a;
    float b;
    float x;
    float y;
    float z;
    unsigned int flags;
    char p[8];
} Cell;

typedef struct Row
{
    unsigned int flags;
    char pad[0x34 - 4];
    Cell c[13];
    char tail[480 - 0x34 - 13 * 32];
} Row;

int Script_VarIndex(Script *s, int a);
void RenderTask_AnimatePos(Script *s, int a, int b, int c, int d, int mode);

int *ScriptOp_21(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].c[j].b = ((Row *)s->owner->tasks)[i].c[j].a = (float)v;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000000;
        ((Row *)s->owner->tasks)[i].flags |= 3;
        s->pc += 4;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 0);
        s->pc += 5;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 1);
        s->pc += 5;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 2);
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        ((Row *)s->owner->tasks)[i].c[j].x = (float)x;
        ((Row *)s->owner->tasks)[i].c[j].y = (float)y;
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000008;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 6;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int z = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000020;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        ((Row *)s->owner->tasks)[i].c[j].x = (float)x;
        ((Row *)s->owner->tasks)[i].c[j].y = (float)y;
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z / 100.0f;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000008;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 6;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int k = Script_VarIndex(s, s->pc[3]);
        s->owner->vars[k] = (int)((Row *)s->owner->tasks)[i].c[j].b;
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}
}
