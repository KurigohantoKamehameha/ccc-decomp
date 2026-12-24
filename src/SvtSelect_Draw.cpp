#include "game/screen_state.h"
#include "game/layout.h"
#include "game/svt_select.h"
#include "game/vec_copy.h"
#include "game/chunk_funcs.h"
#include "game/layout_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/layout_globals.h"

struct Ref {
    int id;
};

extern "C" const char *g_SvtSelectHelpPart;
extern "C" const ScreenStateFunc SvtSelect_UpdateOpen_method;
extern "C" const ScreenStateFunc SvtSelect_UpdateMain_method;
extern "C" const ScreenStateFunc SvtSelect_UpdateClose_method;

void SvtSelect_Draw(SvtSelect *dialog)
{
    ScreenState *state = &dialog->state;
    if (SvtSelect_IsState(state, SvtSelect_UpdateOpen_method) ||
        SvtSelect_IsState(state, SvtSelect_UpdateMain_method) ||
        SvtSelect_IsState(state, SvtSelect_UpdateClose_method)) {
        Layout_Draw(&dialog->layout);
        PopupDialog_Draw(&dialog->dialog);
        Ref *ref = ((Ref *)&dialog->params);
        const char *text = (const char *)(Chunk_Find((int *)(((char *)&dialog->text)), ref->id));
        if (text) {
            LayoutColor color = Layout_GetPartColorNamed(&dialog->layout, g_SvtSelectHelpPart);
            Pos2 pos(0.0f, 0.0f);
            Layout_GetPartPos(&dialog->layout, Layout_FindPart(&dialog->layout, g_SvtSelectHelpPart), (Vec2 *)&pos);
            pos.y += (*(Size2 *)&g_LayoutTextScale).h * 0.5f;
            Layout_DrawText(
                &dialog->layout, (const Vec2 *)&pos, (const Vec2 *)((Size2 *)&g_LayoutTextScale), text, color.word, 0, 3);
        }
    }
}
