extern "C" {
#include "game/layout.h"
#include "game/svt_select.h"
}

extern "C" void SvtSelect_CallState(SvtSelect *, SvtSelect *);
extern "C" void Layout_Update(Layout *);
extern "C" void PopupDialog_Update(SvtSelect *);
extern "C" void SvtSelect_Close(void);

extern "C" void SvtSelect_Update(SvtSelect *select)
{
    SvtSelect_CallState(((SvtSelect *)&select->state), select);
    Layout_Update(&select->layout);
    PopupDialog_Update(((SvtSelect *)&select->dialog));
    SvtSelectParams *c = &select->params;
    if (c->finished == 1)
        SvtSelect_Close();
}
