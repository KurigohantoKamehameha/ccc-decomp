typedef struct Sub { char pad0[0x48]; char state[1]; } Sub;
typedef struct Menu { char pad0[0x48]; Sub *sub; } Menu;
typedef struct Script { char pad0[8]; int *pc; char padC[0x70 - 0xC]; int f70; int f74; } Script;
extern Menu *D_08A29B10;
void func_08914454(Sub *s, int on);
int func_08914714(Menu *m);
int func_089153CC(void *p, int a);
int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        func_08914454(D_08A29B10->sub, 1);
        s->pc++;
        break;
    case 1:
        func_08914454(D_08A29B10->sub, 0);
        s->pc++;
        break;
    case 2: {
        int v = func_08914714(D_08A29B10);
        s->f70 = v;
        s->f74 = v;
        s->pc++;
        break;
    }
    case 3:
        s->f70 = 0;
        s->f74 = 0;
        if (func_089153CC(D_08A29B10->sub->state, 0) == 0) {
            s->f70 = 1;
            s->f74 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}
