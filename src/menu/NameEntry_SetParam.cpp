#include "game/name_request.h"

struct NameEntryView {
    char p[0x14];
    NameRequest cur;
};

inline bool Same(const NameRequest *nameRequest, const NameRequest *b)
{
    return nameRequest == b;
}

inline bool Diff(const NameRequest *nameRequest, const NameRequest *other)
{
    return !Same(nameRequest, other);
}

extern "C" void NameEntry_SetParam(NameEntryView *o, NameRequest *v)
{
    NameRequest *c = &o->cur;
    if (Diff(v, c))
        *c = *v;
}
