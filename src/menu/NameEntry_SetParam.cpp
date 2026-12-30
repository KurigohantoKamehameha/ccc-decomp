#include "game/name_entry_funcs.h"
#include "game/name_request.h"

inline bool Same(const NameRequest *nameRequest, const NameRequest *b)
{
    return nameRequest == b;
}

inline bool Diff(const NameRequest *nameRequest, const NameRequest *other)
{
    return !Same(nameRequest, other);
}

void NameEntry_SetParam(ScreenState *state, NameRequest *v)
{
    NameRequest *c = (NameRequest *)(state + 1);
    if (Diff(v, c))
        *c = *v;
}
