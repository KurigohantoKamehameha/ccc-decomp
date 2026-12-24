#include "game/script_context.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/render_task.h"

extern "C" {
typedef struct Layout {
    char p[0x88];
    RenderTask *rows;
} Layout;

typedef struct Row
{
    char p0[0x1C];
    Layout *layout;
    int type;
    int param;
    char tail[0x1B8];
} Row;

typedef struct Names
{
    char p[0x10];
    char *names;
} Names;

extern ScriptContext g_ScriptContext;
unsigned int strlen(const char *s);
char *strcpy(char *d, const char *s);
void *memset(void *p, int c, unsigned int n);
void LayoutRes_ReturnCopy(int a, Layout *l);
void Mob_SetPriority(Layout *l, int a);
void Mob_MoveRootParts(Layout *l, Vec3A *v);
void Mob_SetPartImage(Layout *l, int a, int b, int c);
void Mob_SetPartFlags(Layout *l, int a);
void Mob_ClearPartFlags(Layout *l, int a);

int *ScriptOp_ExtData(Script *s)
{
    int *pc;
    Vec3A v;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        LayoutRes_Load(s->pc + 3, a, (void *)b);
        pc = s->pc;
        n = strlen((const char *)(pc + 3)) + 1;
        pc += ((n + 3) & ~3) / 4 + 3;
        s->pc = pc;
        break;
    }
    case 1:
        LayoutRes_Unload(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].type = 10;
        ((Row *)s->owner->tasks)[i].layout = (Layout *)LayoutRes_Get(a, b);
        ((Row *)s->owner->tasks)[i].param = 0;
        if (a == 0x34 || a == 0x35)
            ((Row *)s->owner->tasks)[i].type = 0x1D;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Layout *l = ((Row *)s->owner->tasks)[i].layout;
        if (l)
            LayoutRes_ReturnCopy(a, l);
        s->pc += 3;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetFrame(((Row *)s->owner->tasks)[i].layout, a);
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetPriority(((Row *)s->owner->tasks)[i].layout, a);
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int a = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].layout->rows[j].link = a;
        s->pc += 4;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        int z = Script_Arg(s, s->pc[4]);
        Layout *l = ((Row *)s->owner->tasks)[i].layout;
        v.x = (float)x;
        v.y = (float)y;
        v.z = (float)z;
        Mob_MoveRootParts(l, &v);
        s->pc += 5;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].layout->rows[j].flags |= 0x400;
        s->pc += 4;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].layout->rows[j].flags &= ~0x400;
        s->pc += 4;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        int c = Script_Arg(s, s->pc[4]);
        Mob_SetPartImage(((Row *)s->owner->tasks)[i].layout, a, b, c);
        s->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        Mob_SetPartFrame(((Row *)s->owner->tasks)[i].layout, a, b);
        s->pc += 4;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetPartFlags(((Row *)s->owner->tasks)[i].layout, a);
        s->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_ClearPartFlags(((Row *)s->owner->tasks)[i].layout, a);
        s->pc += 3;
        break;
    }
    case 14: {
        int n = Script_Arg(s, s->pc[1]);
        if (((Names *)g_ScriptContext.extData)->names == 0) {
            ((Names *)g_ScriptContext.extData)->names = (char *)Mem_NewArray(n << 5);
            memset(((Names *)g_ScriptContext.extData)->names, 0, n << 5);
        }
        s->pc += 2;
        break;
    }
    case 15: {
        int n;
        int i = Script_Arg(s, s->pc[1]);
        strcpy(((Names *)g_ScriptContext.extData)->names + i * 32, (const char *)(s->pc + 2));
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    }
    return s->pc;
}
}
