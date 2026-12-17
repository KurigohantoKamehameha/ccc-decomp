typedef struct Mob { unsigned int flags; char p4[0x10]; int f14; char p18[4]; int *f1C; char p20[4]; int f24; } Mob;
typedef struct { char p0[4]; int f4; char p8[0x14]; void *f1C; char p20[4]; Mob *mob; char tail[480 - 0x28]; } Row;
typedef struct { char p[0x88]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; char p78[0xD4 - 0x78]; Ctx *ctx; } Script;
typedef struct { char p[0x84]; int f84; } Res;
int Script_Arg(Script *s, int a);
unsigned int strlen(const char *s);
void func_088E5674(int *name, int v);
void func_088E5754(int v);
Mob *func_088E5858(int a, Res *r, int b, int c, int d);
void func_088E59CC(Mob *m);
void Mob_Play(Mob *m, int a, int b, int c);
void func_088E5DB4(Mob *m, int v);
int *ScriptOp_MobCtrl(Script *s)
{
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int v = Script_Arg(s, s->pc[1]);
        func_088E5674(s->pc + 2, v);
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    case 1:
        func_088E5754(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Res *r = (Res *)s->ctx->rows[i].f1C;
        s->ctx->rows[i].mob = func_088E5858(v, r, r->f84, 0, 0);
        s->pc += 3;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = s->ctx->rows[i].mob;
        if (m) {
            func_088E59CC(m);
            s->ctx->rows[i].mob = 0;
        }
        s->pc += 2;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].mob->f1C[j] = v;
        s->pc += 4;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = s->ctx->rows[i].mob;
        Mob_Play(m, -1, a, 0);
        if (on) m->flags |= 1;
        else m->flags &= ~1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        Row *r = &s->ctx->rows[i];
        Mob *m = r->mob;
        if (r->f4 == -1) {
            s->pc += 2;
            return 0;
        }
        if (!(m->flags & 1) && !(m->flags & 2)) return 0;
        s->pc += 2;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].mob->flags |= v;
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].mob->flags &= ~v;
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        func_088E5DB4(s->ctx->rows[i].mob, v);
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].mob->f24 = v;
        s->pc += 3;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = s->ctx->rows[i].mob;
        s->res = 1;
        s->res2 = 1;
        if (!(m->flags & 1) && !(m->flags & 2)) {
            s->res = 0;
            s->res2 = 0;
        }
        s->pc += 2;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = s->ctx->rows[i].mob;
        if (m->f14 != a) {
            Mob_Play(m, -1, a, 0);
            if (on) m->flags |= 1;
            else m->flags &= ~1;
        }
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}
