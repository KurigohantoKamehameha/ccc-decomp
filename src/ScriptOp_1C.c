typedef struct Script { char pad0[8]; int *pc; char padC[0x70 - 0xC]; int f70; int f74; } Script;
typedef struct Inv { int f0; int count; } Inv;
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
int *Script_ReadOperand(Script *s, int *pc, int **a);
int Item_CountOwnedInCategory(int cat);
int func_08804978(int a, int b);
int func_08804890(int a, int b, int c);
Inv *Item_GetInv(int a, int b);
int *ScriptOp_1C(Script *s)
{
    int *a;
    int *b;
    int *c;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 1: {
        int v = Item_CountOwnedInCategory(2);
        s->f70 = v;
        s->f74 = v;
        s->pc++;
        break;
    }
    case 0x32: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = func_08804978(*a, *b);
        s->f70 = v;
        s->f74 = v;
        break;
    }
    case 0x33: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        v = func_08804890(*a, *b, *c);
        s->f70 = v;
        s->f74 = v;
        break;
    }
    case 0x34: {
        Inv *inv;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->f70 = 0;
        s->f74 = 0;
        inv = Item_GetInv(*a, *b);
        if (inv != 0) {
            s->f70 = inv->count;
            s->f74 = inv->count;
        }
        break;
    }
    }
    return s->pc;
}
