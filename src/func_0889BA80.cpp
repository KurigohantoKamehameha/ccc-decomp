#include "game/layout.h"

struct Color { unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } int V() const { return *(const int *)this; } };
struct Named { const char *name; int id; };
struct S { char p[0x50]; Layout lay; Layout ind; char f110[0x3C]; char seq[0x10]; int f15C; char q[0x10]; char f170[0x130]; int f2A0; };
extern "C" {
extern const char *D_08A2933C, *D_08A28D9C;
extern const Named D_089B90B8[4], D_089B90D8[3];
extern const char D_089B8F38[1], D_089B8EE8[1], D_089B8EB0[1];
void func_0889ABE8(void);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, const char *);
void func_088B8148(Layout *, const char *, int);
int func_0889B788(S *);
void Layout_SetPartNamed(Layout *, const char *, int);
void func_088B81F8(Layout *, int);
int func_088B8228(Layout *);
void func_088740C8(void *, int);
int Se_Play(int);
void func_088BAA6C(void *);
void func_088BAABC(void *, int);
int func_0889B628(S *);
int Layout_FindPart(Layout *, const char *);
void func_088B7C64(Layout *, int, int);
void Layout_PlayMotion(Layout *, int, int, int);
void MenuIndicator_Init(void *);
void func_088B8848(Layout *, int);
void SaveMenu_SetPhase(void *, int);
int Layout_IsMotionStop(Layout *);
void SaveMenu_SetState(void *, const char *, int);
void func_0889BA80(S *s)
{
    switch (s->f15C) {
    case 0:
        if (s->f2A0)
            func_0889ABE8();
        break;
    case 1:
        Layout_Setup(&s->lay, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&s->lay, D_08A2933C);
        func_088B8148(&s->lay, D_08A28D9C, 0xE);
        if (func_0889B788(s)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&s->lay, D_089B90B8[i].name, D_089B90B8[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&s->lay, D_089B90D8[i].name, D_089B90D8[i].id);
        }
        if (s->f2A0 == 2 || s->f2A0 == 3 || s->f2A0 == 4)
            func_088B81F8(&s->lay, 1);
        if (s->f2A0 == 4) {
            func_088740C8(s->f170, func_088B8228(&s->lay));
            Se_Play(0);
            func_088BAA6C(s->f110);
            func_088BAABC(s->f110, func_088B8228(&s->lay));
        }
        if (!func_0889B628(s)) {
            Color c(0xFF969696);
            int part = Layout_FindPart(&s->lay, D_089B8F38);
            int v = c.V();
            func_088B7C64(&s->lay, part, v);
            func_088B7C64(&s->lay, Layout_FindPart(&s->lay, D_089B8EE8), v);
        }
        Layout_PlayMotion(&s->lay, 0, 1, 0);
        MenuIndicator_Init(&s->ind);
        func_088B8848(&s->ind, 0xE);
        func_088B81F8(&s->ind, func_088B8228(&s->lay));
        SaveMenu_SetPhase(s->seq, 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&s->lay) == 1)
            SaveMenu_SetState(s->seq, D_089B8EB0, 0);
        break;
    }
}
}
