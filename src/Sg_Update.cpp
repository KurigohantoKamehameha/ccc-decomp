#include "game/layout.h"
#include "game/sg.h"
extern "C" {
void Layout_Update(void *);
}
extern "C" {

struct Field { char p[0x800]; };

extern Sg *g_Sg;
void Sg_CallState(void *, Sg *);
void FadeRect_Update(void *);
void MenuIndicator_Update(void *);
int TextField_CalcHeight(void *, int);
int MenuInput_SelectUpDown(int *, int, int, unsigned char);
void Sg_SetParam(void *, SgParams *);
void ScrollBar_ScrollUp(void *, int);
void ScrollBar_ScrollDown(void *, int);
void SgAsset_Update(void *);
void Sg_Close(void);
void Sg_Update(Sg *s)
{
    Sg_CallState(((char *)&s->state), s);
    FadeRect_Update(((char *)&s->fade));
    Layout_Update(((char *)&s->layout));
    Layout_Update(((char *)&s->layoutB0));
    Layout_Update(((char *)&s->layout110));
    Layout_Update(((char *)&s->profileBarLayout));
    MenuIndicator_Update(((char *)&s->indicator));
    if (s->mode == 1) {
        Layout_Update(((char *)&s->profileLayout));
        SgParams st = s->params;
        if (st.f10 >= 0) {
            int h = TextField_CalcHeight((char *)s + st.f10 * 0x800 + 0xDD0, 0x1C) - 7;
            if (h < 0)
                h = 0;
            int r = MenuInput_SelectUpDown(&st.fC, h, 0, 0);
            if (r) {
                Sg_SetParam(((char *)&s->state), &st);
                if (r == 1)
                    ScrollBar_ScrollUp(((char *)&s->scrollBar), 1);
                else if (r == 2)
                    ScrollBar_ScrollDown(((char *)&s->scrollBar), 1);
            }
        }
    }
    SgAsset_Update(((char *)&s->asset));
    SgParams st2 = g_Sg->params;
    if (st2.f15 == 1)
        Sg_Close();
}
}
