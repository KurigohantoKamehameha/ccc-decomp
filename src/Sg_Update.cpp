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
void Sg_Update(Sg *sg)
{
    Sg_CallState(((char *)&sg->state), sg);
    FadeRect_Update(((char *)&sg->fade));
    Layout_Update(((char *)&sg->layout));
    Layout_Update(((char *)&sg->layoutB0));
    Layout_Update(((char *)&sg->layout110));
    Layout_Update(((char *)&sg->profileBarLayout));
    MenuIndicator_Update(((char *)&sg->indicator));
    if (sg->mode == 1) {
        Layout_Update(((char *)&sg->profileLayout));
        SgParams st = sg->params;
        if (st.textPage >= 0) {
            int h = TextField_CalcHeight((char *)sg + st.textPage * 0x800 + 0xDD0, 0x1C) - 7;
            if (h < 0)
                h = 0;
            int r = MenuInput_SelectUpDown(&st.scroll, h, 0, 0);
            if (r) {
                Sg_SetParam(((char *)&sg->state), &st);
                if (r == 1)
                    ScrollBar_ScrollUp(((char *)&sg->scrollBar), 1);
                else if (r == 2)
                    ScrollBar_ScrollDown(((char *)&sg->scrollBar), 1);
            }
        }
    }
    SgAsset_Update(((char *)&sg->asset));
    SgParams st2 = g_Sg->params;
    if (st2.finished == 1)
        Sg_Close();
}
}
