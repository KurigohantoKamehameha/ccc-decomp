typedef struct Script Script;
struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; };
typedef struct Task { char p[0x140]; } Task;
void ScriptTask_Init(Task *t);
typedef struct GameState GameState;
struct GameState { int f0; unsigned int f4; };
typedef struct Cam Cam;
struct Cam { char p[0x48]; unsigned int f48; char p4C[0x3B8 - 0x4C]; int f3B8; };
GameState g_GameState;
Cam *D_08A27468;
char D_08A1DDA8[1];
void *Mem_New(int);
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
unsigned int strlen(const char *);
int sprintf(char *, const char *, ...);
int ScriptTask_LoadFile(Task *, char *);
int Flag_Get();
int Flag_Set();
int Flag_SetFloorObject();
int Flag_SetObject();
int Game_LoadInitData();
int Var_Get();
int Var_Set();
int func_08805710();
int func_08805724();
int func_08805870();
int func_08805AD8();
int func_08805B58();
int func_08805B68();
int func_08805D50();
int func_08805DB4();
int func_08805E58();
int func_08805EC8();
int func_08805F44();
int func_08805F60();
int func_08805FB8();
int func_08806000();
int func_08806058();
int func_088060A0();
int func_088060F8();
int func_08806190();
int func_088061D4();
int func_08806214();
int func_08806260();
int func_088062A0();
int func_088062DC();
int func_088062E4();
int func_08806310();
int func_08806368();
int func_088063B0();
int func_088063FC();
int func_0880646C();
int func_088065F0();
int func_08806640();
int func_08806790();
int func_088067CC();
int func_08806800();
int func_0880682C();
int func_088068B4();
int Game_ReleaseAll();
int Save_Reset();
int func_088071B8();
int func_0880731C();
int func_088073C0();
int func_088073FC();
int func_08807430();
int func_0880747C();
int func_08807AD8();
int func_0881F828();
int IfModel_ReleaseAllPacks();
int func_088DB9D0();
int func_0890D438();
int *ScriptOp_Save(Script *s)
{
    int *a;
    int *b;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        func_08805710(1);
        func_088DB9D0(0x20000000);
        s->pc += 1;
        break;
    case 1:
        {
            unsigned int f = g_GameState.f4;
            if (!(f & 0x40200) && (f & 0x100)) {
                if (f & 0x40) func_0881F828(1);
                func_08805710(0);
                D_08A27468->f3B8 = 0x1E;
                D_08A27468->f48 |= 0x40;
                IfModel_ReleaseAllPacks();
            }
        }
        s->pc += 1;
        break;
    case 2:
        Game_LoadInitData();
        s->pc += 1;
        break;
    case 3:
        Game_ReleaseAll();
        s->pc += 2;
        break;
    case 4:
        {
            char buf[32];
            Task *t;
            Task *m;
            GameState *gs;
            gs = 0;
            t = 0;
            m = (Task *)Mem_New(0x140);
            gs = &g_GameState;
            if (m) {
                ScriptTask_Init(m);
                t = m;
            }
            gs->f4 &= 0x800;
            sprintf(buf, D_08A1DDA8);
            r = ScriptTask_LoadFile(t, buf);
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 5:
        r = func_08805724();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08805B58(*a);
        break;
    case 7:
        r = func_08805B68();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 8:
        Save_Reset();
        s->pc += 1;
        break;
    case 9:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088065F0(*a);
        break;
    case 10:
        func_08806640(s->pc + 1);
        {
            int n;
            int *pc = s->pc;
            n = strlen((const char *)(pc + 1)) + 1;
            s->pc = (int *)((char *)pc + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 11:
        s->pc += 1;
        break;
    case 12:
        func_0880747C();
        s->pc += 1;
        break;
    case 13:
        func_0880731C();
        s->pc += 1;
        break;
    case 14:
        func_08806790();
        s->pc += 1;
        break;
    case 15:
        func_0880682C();
        s->pc += 1;
        break;
    case 16:
        func_088068B4();
        s->pc += 1;
        break;
    case 17:
        func_0890D438(0x100, 0);
        s->pc += 1;
        break;
    case 18:
        func_088073C0();
        s->pc += 1;
        break;
    case 19:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08805E58(*a, *b);
        break;
    case 20:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08805EC8(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08807AD8(*a, -1, -1);
        break;
    case 22:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_088063FC(*a, *b);
        break;
    case 23:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0880646C(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 25:
        r = func_088071B8();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 26:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088067CC(*a);
        break;
    case 27:
        func_088073FC();
        s->pc += 1;
        break;
    case 28:
        func_08807430();
        s->pc += 1;
        break;
    case 29:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08806800(*a);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_SetObject(*a, *b);
        break;
    case 31:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08805F44(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 32:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08805F60(*a, *b);
        break;
    case 33:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08805FB8(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 34:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08806000(*a, *b);
        break;
    case 35:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08806058(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 36:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088060A0(*a, *b);
        break;
    case 37:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_088060F8(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 38:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Flag_SetFloorObject(*a, *b);
        break;
    case 39:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_088061D4(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 40:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08806214(*a, *b);
        break;
    case 41:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_088062A0(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 42:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_088062DC(*a, *b);
        break;
    case 43:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_088062E4(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 44:
        func_08806310(s->pc[1], s->pc[2]);
        s->pc += 3;
        break;
    case 45:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08806368(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 46:
        func_088063B0(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 47:
        func_08806260(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 48:
        func_08806190(s->pc[1], s->pc[2], s->pc[3]);
        s->pc += 4;
        break;
    case 100:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Flag_Set(*a, *b);
        break;
    case 101:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Flag_Get(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 102:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Var_Set(*a, *b);
        break;
    case 103:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Var_Get(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 104:
        r = func_08805AD8(-1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 105:
        r = func_08805870(-1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 106:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08805D50(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 107:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08805DB4(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 108:
        {
            int arg = s->pc[1];
            int x = s->pc[2];
            int y = s->pc[3];
            if (Flag_Get(arg)) {
                Var_Set(x, y);
                s->res = 1;
                s->res2 = 1;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 4;
        break;
    case 109:
        {
            int arg = s->pc[1];
            int x = s->pc[2];
            int y = s->pc[3];
            if (!Flag_Get(arg)) {
                Var_Set(x, y);
                s->res = 1;
                s->res2 = 1;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 4;
        break;
    case 120:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 121:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 122:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v > lo && v < hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 123:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v >= lo && v <= hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 124:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v >= lo && v < hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    case 125:
        {
            int arg = s->pc[1];
            int hi = s->pc[3];
            int lo = s->pc[2];
            int v = Var_Get(arg);
            s->res2 = (v > lo && v <= hi) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 4;
        break;
    }
    return s->pc;
}
