#include "game/funcs.h"
#include "game/protos.h"
typedef struct { void *a, *b; } Assets;
typedef struct { char pad[0xB0]; char request[0x10]; int pending; } State;
extern Assets D_08B654E0;
extern const char D_089B7D40[1], D_089B7D60[1], D_089B7D84[1], D_089B7D30[1], D_089B7D20[1];
extern void Mission_SetState(void *, const char *, void *);
void Mission_LoadAssets(State *s)
{
    Assets *assets;
    char *request;
    if (s->pending)
        return;
    assets = &D_08B654E0;
    D_08B654E0.a = 0;
    assets->b = 0;

    int loaded = LayoutRes_Load(D_089B7D40, 0x43E, 1);
    request = s->request;
    if (loaded) {
        if (!ResTable_Add(D_089B7D60, 0x43E))
            goto fail;
        if (!TexBank_Load(D_089B7D84, 0x272, 0))
            goto fail;
        goto success;
    }
fail:
    Mission_SetState(request, D_089B7D30, 0);
    goto done;
success:
    Mission_SetState(request, D_089B7D20, 0);
done:
    return;
}
