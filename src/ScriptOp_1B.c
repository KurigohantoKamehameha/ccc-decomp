typedef struct Script { char pad0[8]; int *pc; char padC[0x70 - 0xC]; int f70; int f74; } Script;
typedef struct G { char pad0[0x18]; int f18; } G;
extern G D_08B5D290;
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
void func_088DB480(int a);
int func_088DB59C(int a, int b);
void func_088DB4A4(int a);
void func_088DB3F4(int a, int b);
int *ScriptOp_1B(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 10:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088DB480(*a);
        break;
    case 11: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = func_088DB59C(*a, *b);
        s->f70 = v;
        s->f74 = v;
        break;
    }
    case 12:
        func_088DB4A4(D_08B5D290.f18);
        s->pc++;
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_088DB3F4(*a, *b);
        break;
    }
    return s->pc;
}
