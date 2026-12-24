#include "game/funcs.h"
#include "game/layout.h"
#include "game/svt_select.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Size { float w; float h; };

struct Ref { int id; };

extern "C" const char *g_SvtSelectHelpPart;
extern "C" Size g_LayoutTextScale;
extern "C" char SvtSelect_UpdateOpen_method[1];
extern "C" char SvtSelect_UpdateMain_method[1];
extern "C" char SvtSelect_UpdateClose_method[1];
extern "C" int SvtSelect_IsState(StateProp *, const char *);
extern "C" void Layout_Draw(Layout *);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Size *, const char *, unsigned int, int, unsigned int);
extern "C" void SvtSelect_Draw(SvtSelect *dialog)
{
    StateProp *state = &dialog->state;
    if (SvtSelect_IsState(state, SvtSelect_UpdateOpen_method) || SvtSelect_IsState(state, SvtSelect_UpdateMain_method) || SvtSelect_IsState(state, SvtSelect_UpdateClose_method)) {
        Layout_Draw(&dialog->layout);
        PopupDialog_Draw(((char *)&dialog->dialog));
        Ref *ref = ((Ref *)&dialog->params);
        const char *text = (const char *)(Chunk_Find((int *)(((char *)&dialog->text)), ref->id));
        if (text) {
            Color color = Layout_GetPartColorNamed(&dialog->layout, g_SvtSelectHelpPart);
            Point pos(0.0f, 0.0f);
            Layout_GetPartPos(&dialog->layout, Layout_FindPart(&dialog->layout, (int)(g_SvtSelectHelpPart)), &pos);
            pos.y += g_LayoutTextScale.h * 0.5f;
            Layout_DrawText(&dialog->layout, &pos, &g_LayoutTextScale, text, color.word, 0, 3);
        }
    }
}
