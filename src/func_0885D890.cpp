#include "game/layout.h"

struct Side;
extern "C" void func_08850520(Side *);
extern "C" void func_0884E748(Side *, int);
struct Side { int w[67]; Side() { func_08850520(this); } ~Side() { func_0884E748(this, 2); } };
struct Slot { int f0, f4, f8, fC; int f10; };
struct Ent { int id, time, state; };
struct S { char p[0x480]; Layout l480; char pad4E0[0x3B0]; int f890, f894; Slot slot[2]; char q[0x30]; Ent ent[2]; };
extern "C" {
extern const char D_089B1798[1], D_089B17A4[1], D_089B17B0[1], D_089B1940[1], D_089B17BC[1], D_089B194C[1], D_089B1934[1], D_089B1964[1];
extern int D_08A29338;
void func_08858D4C(S *);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
bool Layout_IsMotionStop(Layout *);
bool func_088B6C50(Layout *, int);
int func_0884C410(void);
Side func_0884C44C(int);
}
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void func_0885D890(S *s)
{
    if (s->f894 != -1) {
        s->f890++;
        s->f890 = Clamp(s->f890, 0, 4);
    }
    func_08858D4C(s);
    Layout_ShowPartNamed(&s->l480, D_089B1798, true);
    Layout_ShowPartNamed(&s->l480, D_089B17A4, true);
    Layout_ShowPartNamed(&s->l480, D_089B17B0, true);
    Layout_ShowPartNamed(&s->l480, D_089B1940, true);
    Layout_ShowPartNamed(&s->l480, D_089B17BC, true);
    Layout_ShowPartNamed(&s->l480, D_089B194C, true);
    for (int i = 0; i < 2; i++) {
        if (s->slot[i].fC != -1) {
            Layout_ClearFlags(&s->l480, D_08A29338);
            int id = s->slot[i].f0 + 0x1F4005C;
            if (i == 0)
                Layout_SetPartNamed(&s->l480, D_089B1934, id);
            else if (i == 1)
                Layout_SetPartNamed(&s->l480, D_089B1964, id);
            func_0884C410();
            Side a = func_0884C44C(0);
            Side b = func_0884C44C(1);
            if (s->slot[i].fC == 0) {
                Layout_PlayMotion(&s->l480, 0x10, 1, 0);
                s->slot[i].fC = 4;
            } else if (s->slot[i].fC == 1) {
                if (!func_088B6C50(&s->l480, 0x11))
                    Layout_PlayMotion(&s->l480, 0x10, 1, 0);
                s->slot[i].fC = 4;
            } else if (s->slot[i].fC == 2) {
                if (!func_088B6C50(&s->l480, 0x11))
                    Layout_PlayMotion(&s->l480, 0x10, 1, 1);
                s->slot[i].fC = 5;
            } else if (s->slot[i].fC == 3) {
            } else if (s->slot[i].fC == 4) {
                if (Layout_IsMotionStop(&s->l480))
                    s->slot[i].fC = 3;
            } else if (s->slot[i].fC == 5) {
                if (Layout_IsMotionStop(&s->l480))
                    s->slot[i].fC = -1;
            }
        }
        if (s->ent[i].id != -1) {
            if (s->ent[i].state == 0) {
                if (++s->ent[i].time > 5) {
                    s->ent[i].state = 1;
                    s->ent[i].time = 0;
                }
            } else if (s->ent[i].state == 1) {
                if (++s->ent[i].time > 19) {
                    s->ent[i].state = 2;
                    s->ent[i].time = 0;
                }
            } else if (s->ent[i].state == 2) {
                if (++s->ent[i].time > 3)
                    s->ent[i].id = -1;
            }
        }
    }
}
