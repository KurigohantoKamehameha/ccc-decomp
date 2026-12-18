typedef struct { char p[0xC]; int fC; int f10; int f14; int f18; } Font;
typedef struct { char p0[0x1C]; char *text; int f20; Font *font; int f28; int f2C; char tail[480 - 0x30]; } Row;
typedef struct { char p[0x4C]; int *vars; char p50[0x88 - 0x50]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0x44 - 0xC]; char *base; char p48[0x70 - 0x48]; int res; int res2; char p78[0xD4 - 0x78]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int func_0893ADC8(Script *s, int a);
int Text_Parse(char *s, int a, int b, int c, int d, int *e, int *f, int g, int *h, int *i, int j);
int func_0893B884(Row *r);
void func_0893B8B4(Row *r, int a);
void func_0893B8C8(Row *r, int a);
void func_0893B8DC(Row *r, int a);
void func_0893B8F0(Row *r, int a);
void func_0893B8A0(Row *r, int a);
void func_0893BBE8(char *a, char *b);
int func_0893BBF0(char *p);
void func_0893BC84(Script *s, Row *r, int a, int b, int c);
void func_0893BCAC(Script *s, char *t, int a, int b);
int func_0893BC50(Row *r);
void DialogBox_DrawFullScreenArrow(Script *s, Row *r, float *x, float *y);
void func_0893B904(Row *r, int a, int b);
void func_0893CB94(char *p);
void func_0893BC7C(Script *s, Row *r);
void Difficulty_GetRates(int *a, int *b);
void func_0893BC00(int a);
int *ScriptOp_Motion(Script *s)
{
    int x;
    int y;
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f20 = x;
        s->pc += 3;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f20 = x;
        {
            int off = s->pc[3];
            s->ctx->rows[i].text = (s->base + off);
        }
        s->pc += 4;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f20 = x;
        s->ctx->rows[i].font = (Font *)y;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int v;
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        v = Script_Arg(s, s->pc[4]);
        s->ctx->rows[i].f20 = x;
        s->ctx->rows[i].font = (Font *)y;
        s->ctx->rows[i].f28 = v;
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].font = (Font *)x;
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f28 = x;
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f2C = x;
        s->pc += 3;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            s->ctx->rows[i].font = (Font *)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            s->ctx->rows[i].f28 = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            s->ctx->rows[i].f2C = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            s->ctx->rows[i].text = (s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 11: {
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        i = Script_Arg(s, *s->pc);
        {
            int off = *a;
            s->ctx->rows[i].text = s->base + off;
        }
        s->pc += 1;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        s->ctx->rows[i].text = 0;
        s->pc += 2;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        Font *f;
        s->ctx->rows[i].f20 = 9;
        {
            int off = s->pc[2];
            s->ctx->rows[i].text = (s->base + off);
        }
        {
            int off = s->pc[3];
            s->ctx->rows[i].font = (Font *)(s->base + off);
        }
        f = s->ctx->rows[i].font;
        n = 0;
        f->fC = 0;
        Text_Parse(s->ctx->rows[i].text, f->f14, f->f18, f->f10, -1, 0, &n, 0, 0, 0, 10);
        s->res = n;
        s->res2 = n;
        s->pc += 4;
        break;
    }
    case 51: {
        int i = Script_Arg(s, s->pc[1]);
        int r = func_0893B884(&s->ctx->rows[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 52: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        func_0893B8B4(&s->ctx->rows[i], x);
        s->pc += 3;
        break;
    }
    case 53: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        func_0893B8C8(&s->ctx->rows[i], x);
        s->pc += 3;
        break;
    }
    case 54: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        func_0893B8DC(&s->ctx->rows[i], x);
        s->pc += 3;
        break;
    }
    case 55: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        func_0893B8F0(&s->ctx->rows[i], x);
        s->pc += 3;
        break;
    }
    case 56: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        Font *f;
        {
            int off = s->pc[2];
            s->ctx->rows[i].font = (Font *)(s->base + off);
        }
        f = s->ctx->rows[i].font;
        n = 0;
        f->fC = 0;
        Text_Parse(s->ctx->rows[i].text, f->f14, f->f18, f->f10, -1, 0, &n, 0, 0, 0, 10);
        s->res = n;
        s->res2 = n;
        s->pc += 3;
        break;
    }
    case 57: {
        int n;
        x = Script_Arg(s, s->pc[2]);
        n = 0;
        {
            int off = s->pc[1];
            Text_Parse(s->base + off, 14, 14, x, -1, 0, &n, 0, 0, 0, 10);
        }
        s->res = n;
        s->res2 = n;
        s->pc += 3;
        break;
    }
    case 58: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        func_0893B8A0(&s->ctx->rows[i], x);
        s->pc += 3;
        break;
    }
    case 59:
        {
            int o1 = s->pc[1];
            func_0893BBE8(s->base + o1, s->base + s->pc[2]);
        }
        s->pc += 3;
        break;
    case 60: {
        int off = s->pc[1];
        int r = func_0893BBF0(s->base + off);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 61: {
        int i = Script_Arg(s, s->pc[1]);
        int v;
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        v = Script_Arg(s, s->pc[4]);
        func_0893BC84(s, &s->ctx->rows[i], x, y, v);
        s->pc += 5;
        break;
    }
    case 62: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        func_0893BCAC(s, s->ctx->rows[i].text, x, y);
        s->pc += 4;
        break;
    }
    case 63: {
        int i = Script_Arg(s, s->pc[1]);
        int r = func_0893BC50(&s->ctx->rows[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 64: {
        int i = Script_Arg(s, s->pc[1]);
        float fx, fy;
        x = func_0893ADC8(s, s->pc[2]);
        y = func_0893ADC8(s, s->pc[3]);
        DialogBox_DrawFullScreenArrow(s, &s->ctx->rows[i], &fx, &fy);
        s->ctx->vars[x] = (int)fx;
        s->ctx->vars[y] = (int)fy;
        s->pc += 4;
        break;
    }
    case 65: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        func_0893B904(&s->ctx->rows[i], x, y);
        s->pc += 4;
        break;
    }
    case 66:
        {
            int off = s->pc[1];
            func_0893CB94(s->base + off);
        }
        s->pc += 2;
        break;
    case 67: {
        int i = Script_Arg(s, s->pc[1]);
        func_0893BC7C(s, &s->ctx->rows[i]);
        s->pc += 2;
        break;
    }
    case 68: {
        int i = Script_Arg(s, s->pc[1]);
        Difficulty_GetRates(&x, &y);
        func_0893B8B4(&s->ctx->rows[i], x);
        s->pc += 2;
        break;
    }
    case 69: {
        int i = Script_Arg(s, s->pc[1]);
        Difficulty_GetRates(&x, &y);
        func_0893B8C8(&s->ctx->rows[i], y);
        s->pc += 2;
        break;
    }
    case 70: {
        int i = Script_Arg(s, s->pc[1]);
        Row *rows;
        Row *r;
        Font *f, *g;
        int *p;
        x = Script_Arg(s, s->pc[2]);
        rows = s->ctx->rows;
        r = &rows[i];
        f = r->font;
        g = rows[x].font;
        if (f && g) {
            int w1, w2;
            Text_Parse(r->text, f->f14, f->f18, f->f10, -1, &w1, 0, 0, 0, 0, 10);
            Text_Parse(s->ctx->rows[x].text, g->f14, g->f18, g->f10, -1, &w2, 0, 0, 0, 0, 10);
            int b = w2 < w1;
            p = s->pc + 3;
            s->res2 = b ? (s->res = w1) : (s->res = w2);
        } else {
            s->res = 0;
            s->res2 = 0;
            p = s->pc + 3;
        }
        s->pc = p;
        break;
    }
    case 71: {
        int i = Script_Arg(s, s->pc[1]);
        func_0893BC00(i);
        s->pc += 2;
        break;
    }
    }
    return s->pc;
}
