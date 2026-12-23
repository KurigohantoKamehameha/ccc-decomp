#include "game/layout.h"

struct Side;
extern "C" void func_08850520(Side *);
extern "C" void func_0884E748(Side *, int);
struct Side { int w[67]; Side() { func_08850520(this); } ~Side() { func_0884E748(this, 2); } };
struct S { char p[0x480]; Layout l480; char pad4E0[0x3B0]; };
extern "C" {
extern const char D_089B1928[1], D_089B1934[1], D_089B1958[1], D_089B1964[1], D_089B17A4[1], D_089B17BC[1], D_089B17B0[1], D_089B1940[1], D_089B194C[1], D_089B1798[1];
extern int D_08A29338;
void Layout_ClearFlags(Layout *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_SetPartNamed(Layout *, const char *, int);
int func_0884C410(void);
Side func_0884C44C(int);
bool func_0884B8A8(int);
bool func_0884B8B4(int);
bool func_0884B8C0(int);
bool func_0884B8CC(int);
bool func_0884B8E0(int);
}
extern "C" void func_0885AD90(S *s, int who, bool hide)
{
    Layout_ClearFlags(&s->l480, D_08A29338);
    int ta = -1, tb = -1;
    if (hide) {
        if (who == 0) {
            Layout_ShowPartNamed(&s->l480, D_089B17A4, false);
            Layout_ShowPartNamed(&s->l480, D_089B17BC, false);
            Layout_ShowPartNamed(&s->l480, D_089B1928, false);
            Layout_ShowPartNamed(&s->l480, D_089B1934, false);
            Layout_SetPartNamed(&s->l480, D_089B17B0, 0x1F400C6);
            Layout_SetPartNamed(&s->l480, D_089B17BC, -1);
            Layout_SetPartNamed(&s->l480, D_089B1940, 0x1F40098);
            Layout_SetPartNamed(&s->l480, D_089B194C, -1);
        } else if (who == 1) {
            Layout_ShowPartNamed(&s->l480, D_089B1798, false);
            Layout_ShowPartNamed(&s->l480, D_089B17B0, false);
            Layout_ShowPartNamed(&s->l480, D_089B1958, false);
            Layout_ShowPartNamed(&s->l480, D_089B1964, false);
            Layout_SetPartNamed(&s->l480, D_089B17B0, -1);
            Layout_SetPartNamed(&s->l480, D_089B17BC, 0x1F400C7);
            Layout_SetPartNamed(&s->l480, D_089B1940, -1);
            Layout_SetPartNamed(&s->l480, D_089B194C, 0x1F40098);
        }
        Layout_ShowPartNamed(&s->l480, D_089B1928, false);
        Layout_ShowPartNamed(&s->l480, D_089B1934, false);
        Layout_ShowPartNamed(&s->l480, D_089B1934, false);
        Layout_ShowPartNamed(&s->l480, D_089B1958, false);
        Layout_ShowPartNamed(&s->l480, D_089B1964, false);
        Layout_ShowPartNamed(&s->l480, D_089B1964, false);
    } else {
        Layout_SetPartNamed(&s->l480, D_089B17B0, 0x1F400C6);
        Layout_SetPartNamed(&s->l480, D_089B17BC, 0x1F400C7);
        int turn = func_0884C410();
        Side a = func_0884C44C(0);
        int id = a.w[turn];
        if (func_0884B8A8(id))
            ta = 0x1F40099;
        else if (func_0884B8B4(id))
            ta = 0x1F40093;
        else if (func_0884B8C0(id))
            ta = 0x1F40094;
        else if (func_0884B8CC(id))
            ta = 0x1F400A5;
        else if (func_0884B8E0(id))
            ta = 0x1F40097;
        Layout_SetPartNamed(&s->l480, D_089B1940, ta);
        Side b = func_0884C44C(1);
        int id2 = b.w[turn];
        if (func_0884B8A8(id2))
            tb = 0x1F40099;
        else if (func_0884B8B4(id2))
            tb = 0x1F40093;
        else if (func_0884B8C0(id2))
            tb = 0x1F40094;
        else if (func_0884B8CC(id2))
            tb = 0x1F400A5;
        else if (func_0884B8E0(id2))
            tb = 0x1F40097;
        Layout_SetPartNamed(&s->l480, D_089B194C, tb);
        if (who == 0) {
            Layout_ShowPartNamed(&s->l480, D_089B1928, true);
            Layout_ShowPartNamed(&s->l480, D_089B1934, true);
            Layout_ShowPartNamed(&s->l480, D_089B1958, false);
            Layout_ShowPartNamed(&s->l480, D_089B1964, false);
        } else if (who == 1) {
            Layout_ShowPartNamed(&s->l480, D_089B1958, true);
            Layout_ShowPartNamed(&s->l480, D_089B1964, true);
            Layout_ShowPartNamed(&s->l480, D_089B1928, false);
            Layout_ShowPartNamed(&s->l480, D_089B1934, false);
        }
    }
}
