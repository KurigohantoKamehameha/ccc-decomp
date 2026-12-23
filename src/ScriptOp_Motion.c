#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
#include "game/render_task.h"
typedef struct { char p[0xC]; int fC; int f10; int f14; int f18; } Font;

int Script_VarIndex(Script *s, int a);
int TextTask_GetPos(RenderTask *r);
void TextTask_SetF4(RenderTask *r, int a);
void TextTask_SetF8(RenderTask *r, int a);
void TextTask_SetPos(RenderTask *r, int a);
void TextTask_SetWrap(RenderTask *r, int a);
void TextTask_SetF0(RenderTask *r, int a);
void func_0893BBE8(char *a, char *b);
int func_0893BBF0(char *p);
void func_0893BC84(Script *s, RenderTask *r, int a, int b, int c);
void func_0893BCAC(Script *s, char *t, int a, int b);
int RenderTask_GetMobId(RenderTask *r);
void DialogBox_DrawFullScreenArrow(Script *s, RenderTask *r, float *x, float *y);
void TextTask_SetSize(RenderTask *r, int a, int b);
void ScreenFilter_Set(char *p);
void func_0893BC7C(Script *s, RenderTask *r);
void DialogBox_SetOutline(int a);
int *ScriptOp_Motion(Script *s)
{
    int x;
    int y;
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        s->pc += 3;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        {
            int off = s->pc[3];
            ((RenderTask *)s->owner->tasks)[i].text = (s->base + off);
        }
        s->pc += 4;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        ((RenderTask *)s->owner->tasks)[i].font = (Font *)y;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int v;
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        v = Script_Arg(s, s->pc[4]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        ((RenderTask *)s->owner->tasks)[i].font = (Font *)y;
        ((RenderTask *)s->owner->tasks)[i].f28 = v;
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].font = (Font *)x;
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].f28 = x;
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].f2C = x;
        s->pc += 3;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].font = (Font *)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].f28 = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].f2C = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].text = (s->base + off);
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
            ((RenderTask *)s->owner->tasks)[i].text = s->base + off;
        }
        s->pc += 1;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        ((RenderTask *)s->owner->tasks)[i].text = 0;
        s->pc += 2;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        Font *f;
        ((RenderTask *)s->owner->tasks)[i].type = 9;
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].text = (s->base + off);
        }
        {
            int off = s->pc[3];
            ((RenderTask *)s->owner->tasks)[i].font = (Font *)(s->base + off);
        }
        f = ((RenderTask *)s->owner->tasks)[i].font;
        n = 0;
        f->fC = 0;
        Text_Parse(((RenderTask *)s->owner->tasks)[i].text, f->f14, f->f18, f->f10, -1, 0, &n, 0, 0, 0, 10);
        s->res = n;
        s->res2 = n;
        s->pc += 4;
        break;
    }
    case 51: {
        int i = Script_Arg(s, s->pc[1]);
        int r = TextTask_GetPos(&((RenderTask *)s->owner->tasks)[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 52: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetF4(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 53: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetF8(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 54: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetPos(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 55: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetWrap(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 56: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        Font *f;
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].font = (Font *)(s->base + off);
        }
        f = ((RenderTask *)s->owner->tasks)[i].font;
        n = 0;
        f->fC = 0;
        Text_Parse(((RenderTask *)s->owner->tasks)[i].text, f->f14, f->f18, f->f10, -1, 0, &n, 0, 0, 0, 10);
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
        TextTask_SetF0(&((RenderTask *)s->owner->tasks)[i], x);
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
        func_0893BC84(s, &((RenderTask *)s->owner->tasks)[i], x, y, v);
        s->pc += 5;
        break;
    }
    case 62: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        func_0893BCAC(s, ((RenderTask *)s->owner->tasks)[i].text, x, y);
        s->pc += 4;
        break;
    }
    case 63: {
        int i = Script_Arg(s, s->pc[1]);
        int r = RenderTask_GetMobId(&((RenderTask *)s->owner->tasks)[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 64: {
        int i = Script_Arg(s, s->pc[1]);
        float fx, fy;
        x = Script_VarIndex(s, s->pc[2]);
        y = Script_VarIndex(s, s->pc[3]);
        DialogBox_DrawFullScreenArrow(s, &((RenderTask *)s->owner->tasks)[i], &fx, &fy);
        s->owner->vars[x] = (int)fx;
        s->owner->vars[y] = (int)fy;
        s->pc += 4;
        break;
    }
    case 65: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        TextTask_SetSize(&((RenderTask *)s->owner->tasks)[i], x, y);
        s->pc += 4;
        break;
    }
    case 66:
        {
            int off = s->pc[1];
            ScreenFilter_Set(s->base + off);
        }
        s->pc += 2;
        break;
    case 67: {
        int i = Script_Arg(s, s->pc[1]);
        func_0893BC7C(s, &((RenderTask *)s->owner->tasks)[i]);
        s->pc += 2;
        break;
    }
    case 68: {
        int i = Script_Arg(s, s->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetF4(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 2;
        break;
    }
    case 69: {
        int i = Script_Arg(s, s->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetF8(&((RenderTask *)s->owner->tasks)[i], y);
        s->pc += 2;
        break;
    }
    case 70: {
        int i = Script_Arg(s, s->pc[1]);
        RenderTask *rows;
        RenderTask *r;
        Font *f, *g;
        int *p;
        x = Script_Arg(s, s->pc[2]);
        rows = ((RenderTask *)s->owner->tasks);
        r = &rows[i];
        f = r->font;
        g = rows[x].font;
        if (f && g) {
            int w1, w2;
            Text_Parse(r->text, f->f14, f->f18, f->f10, -1, &w1, 0, 0, 0, 0, 10);
            Text_Parse(((RenderTask *)s->owner->tasks)[x].text, g->f14, g->f18, g->f10, -1, &w2, 0, 0, 0, 0, 10);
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
        DialogBox_SetOutline(i);
        s->pc += 2;
        break;
    }
    }
    return s->pc;
}
