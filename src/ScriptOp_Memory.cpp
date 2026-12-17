struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; };
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" int *ScriptOp_Memory(Script *s)
{
    int *a;
    int *b;
    float *fa;
    float *fb;
    float *fc;
    float *fd;
    float *fe;
    float *ff;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a - *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 1: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *b;
        s->res = v;
        *a = v;
        s->res2 = v;
        break;
    }
    case 2: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 3: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 4: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a | *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 5: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a ^ *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 6: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = ~*b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 7: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a + *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 8: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a - *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 9: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a * *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 10: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a / *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 11: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a % *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 12: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & ~*b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 13: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fa, (int **)&fb);
        float v = *fa + *fb;
        int iv = (int)v;
        *fa = v;
        s->res = iv;
        s->res2 = iv;
        break;
    }
    case 20: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fc, (int **)&fd);
        int v = (int)(*fc - *fd);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 21: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fe, (int **)&ff);
        int v = (int)*ff;
        *fe = *ff;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 22: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Rng r;
        int v = r.next() % *a;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 23:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        *a = *a >> *b;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        *a = *a << *b;
        break;
    case 25: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int lo = *a;
        int d = *b - lo;
        Rng r;
        int v = d + r.next() % lo;
        s->res = v;
        s->res2 = v;
        break;
    }
    }
    return s->pc;
}
