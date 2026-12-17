#include "game/stl.h"

struct Event {
    int key;
    char text[0x60];
    int value;
    int extra;
};

struct EventOwner {
    char pad00[0x98];
    int current;
    char pad9C[0x1240 - 0x9C];
    List<Event> events;
};

extern "C" int func_0886BE64(EventOwner *, const char *, int, int);

extern "C" int func_0886BCDC(EventOwner *owner)
{
    if (owner->events.size()) {
        List<Event>::iterator it = owner->events.begin();
        while (it != owner->events.end()) {
            if ((*it).key == owner->current) {
                Event event = *it;
                func_0886BE64(owner, event.text, event.value, event.extra);
                it = owner->events.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
