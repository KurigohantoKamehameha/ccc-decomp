extern "C" {
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/layout_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/svt_select_funcs.h"
}

void SvtSelect_Update(SvtSelect *select)
{
    SvtSelect_CallState(((SvtSelect *)&select->state), select);
    Layout_Update(&select->layout);
    PopupDialog_Update(((SvtSelect *)&select->dialog));
    SvtSelectParams *c = &select->params;
    if (c->finished == 1)
        SvtSelect_Close();
}
