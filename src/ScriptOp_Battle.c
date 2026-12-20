typedef struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; } Script;
typedef struct Battle { char p0[0xE8]; int fE8; char pEC[0xF4 - 0xEC]; void *fF4[4]; char p104[0x348 - 0x104]; unsigned int f348; int f34C; char p350[0x3E0 - 0x350]; void *f3E0; char p3E4[0x400 - 0x3E4]; int f400; } Battle;
extern void *D_08A27468;
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
unsigned int strlen(const char *s);
Battle *Battle_Get(void);
int func_088160E0();
int func_0882D470();
int func_0882FBE0();
int func_088340F8();
int func_0883416C();
int func_08837778();
int func_0883789C();
int func_088379B8();
int func_08837A2C();
int func_08837ABC();
int func_0883CC1C();
int func_0883CD00();
int func_08841760();
int func_0884A8DC(int, int *, unsigned char);
int func_0884A95C(int, int *, unsigned char);
int func_0884BA5C();
int func_0884CA70();
int func_0884CA8C();
int func_0884CAA8();
int func_0884CAB8(Battle *, unsigned char);
int func_0884CAD4();
int func_0884CAE4();
int func_0884CBF4();
int func_0884CC04();
int func_0884CC54();
int func_0884CCF4();
int func_0884CD58();
int func_0884CDBC();
int func_0884CDF0();
int func_0884CE48();
int func_0884D038();
int func_0884D0E4();
int func_0884D2A4();
int func_0884D380();
int func_0884D440();
int func_0884D4AC();
int func_0884D544();
int func_0884D5A8();
int func_0884D76C();
int func_0884DC74();
int func_0884DDA4();
int func_0884DEF4();
int Battle_PlayVoice();
int func_0884E140();
int func_0884E32C();
int Battle_StopVoice();
int func_0884E6C0();
int func_0884E704();
int func_088508B8();
int func_08851398();
int func_08852F14();
int func_08857B14();
int func_08857B30();
int func_08857BD8();
int func_08857C08();
int func_0885AA60();
int func_0894E45C();
void func_0884DC48(Battle *b, int x, int y, float f, float g, float h);
void func_0884DC60(Battle *b, float f, float g, float h, float i);
#define SKIP_STR(p) do { int *p_ = (p); int n_ = strlen((const char *)p_) + 1; (p) = p_ + ((n_ + 3) & ~3) / 4; } while (0)
int *ScriptOp_Battle(Script *s)
{
    int *a;
    int *c;
    unsigned char flags[4];
    int r;
    Battle *b = Battle_Get();
    if (!b) return s->pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        r = func_088508B8(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 1:
        r = func_0884CAA8(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 3:
        r = func_088340F8(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 4:
        r = func_08837778(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 5:
        r = func_0884CAE4(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 6:
        r = func_0884CBF4(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 7:
        r = func_0884CC04(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 10:
        func_0883416C(b);
        s->pc += 1;
        break;
    case 11:
        func_0883789C(b);
        s->pc += 1;
        break;
    case 14:
        func_08851398(b);
        s->pc += 1;
        break;
    case 15:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0884CAB8(b, *a != 0);
        s->res = r;
        s->res2 = r;
        break;
    case 16:
        r = func_0884CAD4(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 17:
        s->res = 1;
        s->res2 = 1;
        s->pc += 1;
        break;
    case 18:
        s->res = 1;
        s->res2 = 1;
        s->pc += 1;
        break;
    case 19:
        func_0884CE48(b);
        s->pc += 1;
        break;
    case 20:
        func_0884D038(b);
        s->pc += 1;
        break;
    case 21:
        func_0884D0E4(b);
        s->pc += 1;
        break;
    case 22:
        func_0884D2A4(b);
        s->pc += 1;
        break;
    case 23:
        func_0884D380(b);
        s->pc += 1;
        break;
    case 24:
        r = func_0884D440(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 25:
        r = func_0884D4AC(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 26:
        r = func_0884CC54(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 27:
        r = func_088379B8(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 28:
        func_08837A2C(b);
        s->pc += 1;
        break;
    case 29:
        if (func_08837ABC(b) == 0) return 0;
        s->pc += 1;
        break;
    case 30:
        func_08857B14(b->f3E0);
        s->pc += 1;
        break;
    case 31:
        if (func_0885AA60(b->f3E0) == 0) return 0;
        s->pc += 1;
        break;
    case 32:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08857C08(b->f3E0, *a);
        break;
    case 33:
        if (func_08857BD8(b->f3E0) == 0) return 0;
        s->pc += 1;
        break;
    case 34:
        func_08857B30(b->f3E0);
        s->pc += 1;
        break;
    case 35:
        {
            int one = 1;
            if (func_088160E0(one) == 1) return 0;
        }
        s->pc += 1;
        break;
    case 36:
        if (func_088160E0(1) != 0) return 0;
        s->pc += 1;
        break;
    case 37:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &c);
        Battle_PlayVoice(b, *a, *c);
        break;
    case 38:
        if (func_0884E140(b) != 0) return 0;
        s->pc += 1;
        break;
    case 39:
        r = func_0884CCF4(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 40:
        r = func_0884CD58(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 41:
        func_0884D544(b);
        s->pc += 1;
        break;
    case 42:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 43:
        s->pc += 1;
        break;
    case 44:
        s->res = 0;
        s->res2 = 0;
        s->pc += 1;
        break;
    case 45:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int v = b->fE8;
            s->res2 = (*a == v) ? (s->res = 1) : (s->res = 0);
        }
        break;
    case 46:
        s->pc += 1;
        break;
    case 47:
        r = func_0884CDBC(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 48:
        func_0884D5A8(b);
        s->pc += 1;
        break;
    case 49:
        r = func_0884CDF0(b);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 50:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08852F14(b, *a);
        break;
    case 51:
        if (func_0884E32C(b) != 0) return 0;
        s->pc += 1;
        break;
    case 52:
        Battle_StopVoice(b);
        s->pc += 1;
        break;
    case 60:
        func_0884CA70(b);
        s->pc += 1;
        break;
    case 61:
        if (func_0884CA8C(b) != 1) return 0;
        s->pc += 1;
        break;
    case 90:
        func_0884D76C(b);
        s->pc += 1;
        break;
    case 91:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (*a > 0) {
            b->f34C = *a;
            b->f348 |= 1;
        }
        break;
    case 92:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (*a >= 0) {
            func_0882FBE0(D_08A27468, 7, 0);
            func_0882D470(D_08A27468, *a);
        }
        break;
    case 100:
        func_0884DC48(b, s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4], (float)s->pc[5]);
        s->pc += 6;
        break;
    case 101:
        func_0884DC60(b, ((float *)s->pc)[1], ((float *)s->pc)[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 102:
        func_0884DC74(b);
        s->pc += 1;
        break;
    case 103:
        func_0884DC48(b, s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4], (float)s->pc[5]);
        s->pc += 6;
        break;
    case 104:
        func_0884DC60(b, ((float *)s->pc)[1], ((float *)s->pc)[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 105:
        func_0884DDA4(b);
        s->pc += 1;
        break;
    case 106:
        {
            int i;
            int *p = s->pc;
            for (i = 0; i < 4; i++) {
                p++;
                flags[i] = *p != 0;
            }
            func_0884DEF4(b, flags);
            s->pc += 5;
        }
        break;
    case 112:
        {
            int i = s->pc[1];
            int arg = s->pc[2];
            void *u;
            if (i < 0 || i > 3) u = 0;
            else {
                void **t = b->fF4;
                t += i;
                u = *t;
            }
            if (u) func_08841760(u, arg);
            s->pc += 3;
        }
        break;
    case 113:
        if (func_0894E45C() == 0) return 0;
        s->pc += 1;
        break;
    case 114:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 115:
        r = func_0884BA5C();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 116:
        {
            s->res2 = (s->pc[1] == b->f400) ? (s->res = 1) : (s->res = 0);
        }
        s->pc += 2;
        break;
    case 117:
        s->pc += 1;
        break;
    case 118:
        s->pc += 1;
        break;
    case 119:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 120:
        func_0884E6C0(b);
        s->pc += 1;
        break;
    case 121:
        func_0884E704(b);
        s->pc += 1;
        break;
    case 150:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &c);
        {
            int **t = (int **)func_0883CC1C(func_0883CD00());
            if (t) *(int *)((char *)*t + *a * 0x6C0) = *c;
        }
        break;
    case 151:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &c);
        {
            int **t = (int **)func_0883CC1C(func_0883CD00());
            if (t) *(int *)((char *)*t + *a * 0x6C0) |= *c;
        }
        break;
    case 152:
        break;
    case 153:
        break;
    case 154:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &c);
        func_0884A8DC(*a, s->pc, *c != 0);
        SKIP_STR(s->pc);
        break;
    case 155:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &c);
        func_0884A95C(*a, s->pc, *c != 0);
        SKIP_STR(s->pc);
        break;
    }
    return s->pc;
}
