typedef struct Script { char pad0[8]; union { int *pc; char *str; }; } Script;
typedef struct Area { char pad0[0x4C]; void **files; char pad50[0xE0 - 0x50]; } Area;
typedef struct Field { char pad0[0xE4]; int area; } Field;
typedef struct G { char pad0[0x18]; Field *field; } G;
extern G D_08B5D290;
extern Area D_08B65670[1];
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int strlen(const char *s);
void File_Free(void *p);
void func_088F6070(int a);
void func_088F6040(int a, unsigned char b);
int *ScriptOp_0E(Script *s)
{
    int *pc = s->pc;
    int *a;
    int *b;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n = strlen(s->str + 4) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        File_Free(D_08B65670[D_08B5D290.field->area].files[*a]);
        pc = s->pc;
        break;
    case 0x14:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        func_088F6070(*a);
        pc = s->pc;
        break;
    case 0x15:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        func_088F6040(*a, *b != 0);
        pc = s->pc;
        break;
    }
    return pc;
}
