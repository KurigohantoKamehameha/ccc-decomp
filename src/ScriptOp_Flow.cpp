#include "game/script.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

struct Rng {
    unsigned int s;

    Rng() : s(rand()) {}

    unsigned short next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

int *ScriptOp_Flow(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        if (s->res != 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 2:
        if (s->res == 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 3:
        if (s->res <= 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 4:
        if (s->res < 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 5:
        if (s->res >= 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 6:
        if (s->res > 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 20:
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 21:
        if (s->res != 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 22:
        if (s->res == 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 23:
        if (s->res <= 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 24:
        if (s->res < 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 25:
        if (s->res >= 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 26:
        if (s->res > 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 30:
        if (s->depth == 0)
            return 0;
        s->depth--;
        s->pc = s->stack[s->depth];
        return s->pc;
    case 31:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*b >= *a || *b < 0)
            s->pc += *a;
        else {
            int off = s->pc[*b];
            s->pc = (int *)(s->base + off);
        }
        return s->pc;
    case 32:
        s->pc = Script_ReadOpOperands2(s, s->pc, &c, &d);
        if (*d >= *c || *d < 0) {
            s->pc += *c;
        } else {
            s->stack[s->depth++] = s->pc + *c;
            s->pc = (int *)(s->base + s->pc[*d]);
        }
        return s->pc;
    case 33: {
        int sum = 0;
        int i;
        int n;
        int t;
        int *p;
        int tgt;
        s->pc = Script_ReadOpOperand(s, s->pc, &e);
        for (i = 0; i < *e; i++)
            sum += s->pc[i * 2];
        Rng r;
        int v = r.next() % sum;
        p = s->pc;
        i = 0;
        for (t = v - *p; t >= 0; t -= *p) {
            p += 2;
            i++;
        }
        n = *e;
        if (i >= n) {
            int k = n - 1;
            p = s->pc + k * 2;
        }
        tgt = p[1];
        if (tgt != 0)
            s->pc = (int *)(s->base + tgt);
        else
            s->pc += n * 2;
        return s->pc;
    }
    case 34: {
        int v = s->pc[2];
        if (s->res2 != v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 35: {
        int v = s->pc[2];
        if (s->res2 == v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 36: {
        int v = s->pc[2];
        if (s->res2 <= v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 37: {
        int v = s->pc[2];
        if (s->res2 < v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 38: {
        int v = s->pc[2];
        if (v <= s->res2) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 39: {
        int v = s->pc[2];
        if (v < s->res2) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    default:
        break;
    }
    {
        int off = s->pc[1];
        s->pc = (int *)(s->base + off);
    }
    return s->pc;
}
