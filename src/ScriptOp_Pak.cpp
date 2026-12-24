#include "game/save.h"
#include "game/script.h"

extern "C" {
extern char D_08A1D950[1];
extern char D_08A1D95C[1];
void Pak_Request(int *path, int a, int b, int c, int d);
int Pak_PendingCount(void);
void ObjFile_ReleaseByFlags(int a, int b);
int Day_GetRound(void);
int sprintf(char *buf, const char *fmt, ...);
void criFs_BeginGroup(char *name, int a);
void criFs_EndGroup(void);
void Pak_Release(int *name);
unsigned int strlen(const char *s);

int *ScriptOp_Pak(Script *s)
{
    int *a;
    int *b;
    char buf[32];
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Pak_Request(s->pc, *a, -1, 0, 0);
        pc = s->pc;
        n = strlen((const char *)pc) + 1;
        pc += ((n + 3) & ~3) / 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int v = Pak_PendingCount();
        s->res = v;
        s->res2 = v;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 2:
        pc = Script_ReadOpOperands2(s, pc, &a, &b);
        s->pc = pc;
        ObjFile_ReleaseByFlags(*a, *b);
        pc = s->pc;
        break;
    case 3:
        if (Pak_PendingCount())
            return 0;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 10: {
        int n = Day_GetRound();
        if (n == -1)
            sprintf(buf, D_08A1D950, g_Save.chapter);
        else
            sprintf(buf, D_08A1D95C, n);
        criFs_BeginGroup(buf, 0);
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 11:
        criFs_EndGroup();
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 12: {
        int n;
        Pak_Release(pc + 1);
        pc = s->pc;
        n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
}
