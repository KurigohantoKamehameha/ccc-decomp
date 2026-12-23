#include "game/layout.h"

extern "C" {
void Layout_ClearFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
void Layout_ShowPartNamed(Layout *, const char *, int);
}
extern "C" {
struct S { char p[0x50]; Layout lay; char padB0[0x1174]; int group; char q[0xE4]; int state; };
extern int g_LayoutHidden;
extern const char *D_08A28A88[2], *D_08A28A90[4];
int func_0887D65C(S *, int);
int Layout_IsMotionStopAt(Layout *, int);
void InfoMatPop_IndexToId(int);
int func_0887D59C(S *, int);
void func_0887D7E0(S *);
void func_0887D160(S *, int, int *);
void InfoMatrixEx_SetCharacterImage(S *, int);
void func_0887CF58(S *s)
{
    int *cur = &s->group;
    if (s->state == 1) {
        Layout_ClearFlags(&s->lay, g_LayoutHidden);
        Layout_PlayMotion(&s->lay, 2, 0, 0);
        s->state = 2;
        bool on = func_0887D65C(s, *cur) != 0;
        for (unsigned int i = 0; i < 2; i++)
            Layout_ShowPartNamed(&s->lay, D_08A28A88[i], on);
    }
    if (Layout_IsMotionStopAt(&s->lay, 2) && s->state == 2) {
        s->state = 3;
    } else if (s->state == 3) {
        InfoMatPop_IndexToId(*cur);
        if (func_0887D59C(s, *cur))
            s->state = 4;
    } else if (s->state == 4) {
        func_0887D7E0(s);
        s->state = 5;
        Layout_PlayMotion(&s->lay, 1, 1, 0);
        Layout_ClearFlags(&s->lay, g_LayoutHidden);
        bool on = func_0887D65C(s, *cur) != 0;
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&s->lay, D_08A28A90[i], on);
        int id = *cur;
        int image = -1;
        func_0887D160(s, id, &image);
        if (!func_0887D59C(s, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(s, image);
    } else if (Layout_IsMotionStopAt(&s->lay, 1) && s->state == 5) {
        s->state = 0;
    }
}
}
