#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/save_menu.h"
typedef struct { int a, b; unsigned char c, d; } Request;

extern char g_SaveMenuText[1];
extern const char SaveMenu_ReleasePack_method[1];
extern void Field_RunScript(void *);
extern void SaveMenu_SetParam(void *, Request *);
extern void MenuIndicator_Release(void *);
extern void SaveMenu_SetState(void *, const char *, void *);
void SaveMenu_Unload(SaveMenu *s)
{
    Request request;
    void *job;
    if (s->mode == 4) {
        Field_RunScript(0);
        if (s->f2B9 == 1)
            GameState_Set(0);
    }
    request.a = s->params.cursor;
    request.b = s->params.f4;
    request.c = 0;
    request.d = 0;
    job = ((char *)&s->state);
    SaveMenu_SetParam(job, &request);
    MenuIndicator_Release(((char *)&s->indicator));
    Layout_Release(&s->layout);
    FileRef_Free(g_SaveMenuText);
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    SaveMenu_SetState(job, SaveMenu_ReleasePack_method, 0);
}
