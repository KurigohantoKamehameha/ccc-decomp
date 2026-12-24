extern "C" {
#include "game/layout.h"
#include "game/svt_select.h"
}




extern "C" void SvtSelect_CallState(SvtSelect *, SvtSelect *);
extern "C" void Layout_Update(Layout *);
extern "C" void PopupDialog_Update(SvtSelect *);
extern "C" void SvtSelect_Close(void);

extern "C" void SvtSelect_Update(SvtSelect *s)
{
    SvtSelect_CallState(((SvtSelect *)&s->state), s);
    Layout_Update(&s->layout);
    PopupDialog_Update(((SvtSelect *)&s->dialog));
    SvtSelectParams *c = &s->params;
    if (c->finished == 1) SvtSelect_Close();
}
