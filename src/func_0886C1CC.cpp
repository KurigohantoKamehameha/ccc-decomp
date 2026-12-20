#include "game/stl.h"

namespace {
struct Event {
    int key, id, target, extra, flags, mode, slot;
    float x, y, z;
    unsigned char kind;
};

struct Owner {
    int field;
    Owner *first, *second;
    char pad[0x98 - 12];
    int current;
    char gap[0x11F0 - 0x9C];
    List<Event> events;
};
}

extern "C" int func_08867DA4(Owner *, int, int, int, int, int);
extern "C" int func_08867E90(Owner *, int, int, int, float, float, float);
extern "C" int func_08867F50(Owner *, int, int);
extern "C" int func_0886C1CC(Owner *owner)
{
    if (owner->events.size()) {
        List<Event>::iterator it;
        it = owner->events.begin();
        while (it != owner->events.end()) {
            if (it->key == owner->current) {
                Event e = *it;
                if (!e.kind) {
                    if (!e.slot) {
                        if (e.target >= 0)
                            func_08867DA4(owner, e.id, e.target, e.flags, e.mode, e.extra);
                        else
                            func_08867E90(owner, e.id, e.flags, e.extra, e.x, e.y, e.z);
                    } else if (e.slot == 1 && owner->first) {
                        if (e.target >= 0)
                            func_08867DA4(owner->first, e.id, e.target, e.flags, e.mode, e.extra);
                        else
                            func_08867E90(owner->first, e.id, e.flags, e.extra, e.x, e.y, e.z);
                    } else if (e.slot == 2 && owner->second) {
                        if (e.target >= 0)
                            func_08867DA4(owner->second, e.id, e.target, e.flags, e.mode, e.extra);
                        else
                            func_08867E90(owner->second, e.id, e.flags, e.extra, e.x, e.y, e.z);
                    }
                } else {
                    if (!e.slot) func_08867F50(owner, e.id, e.extra);
                    else if (e.slot == 1 && owner->first) func_08867F50(owner->first, e.id, e.extra);
                    else if (e.slot == 2 && owner->second) func_08867F50(owner->second, e.id, e.extra);
                }
                it = owner->events.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
