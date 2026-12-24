#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct { int a, b; unsigned char c, d; } Request;
typedef struct { char pad[0x50]; Layout layout; char extra[0x9C]; char job[0x14]; int a,b; char gap168[0x138]; int mode; char gap2A4[0x15]; unsigned char enabled; } State;
extern char g_SaveMenuText[1];
extern const char SaveMenu_ReleasePack_method[1];
extern void Field_RunScript(void *);
extern void SaveMenu_SetParam(void *, Request *);
extern void MenuIndicator_Release(void *);
extern void SaveMenu_SetState(void *, const char *, void *);
void SaveMenu_Unload(State *s)
{
    Request request;
    void *job;
    if (s->mode == 4) {
        Field_RunScript(0);
        if (s->enabled == 1)
            GameState_Set(0);
    }
    request.a = s->a;
    request.b = s->b;
    request.c = 0;
    request.d = 0;
    job = s->job;
    SaveMenu_SetParam(job, &request);
    MenuIndicator_Release(s->extra);
    Layout_Release(&s->layout);
    FileRef_Free(g_SaveMenuText);
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    SaveMenu_SetState(job, SaveMenu_ReleasePack_method, 0);
}
