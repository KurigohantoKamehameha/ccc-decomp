#include "game/funcs.h"
#include "game/protos.h"
typedef struct Pair {
    int first;
    int second;
} Pair;

typedef struct Value {
    Pair fields;
    unsigned char enabled;
    unsigned char kind;
} Value;

typedef struct Property {
    char pad[0x14];
    Value current;
} Property;

typedef struct Screen {
    char pad0[0x230];
    char layout[0x2FC - 0x230];
    Property property;
} Screen;

extern void func_089A2B90(Property *property, const Value *value);

void func_088981FC(Screen *screen)
{
    struct {
        Value next;
        Screen *owner;
    } local;
    local.owner = screen;
    int ready = Layout_IsMotionEnd(screen->layout);
    Screen *owner = local.owner;
    if (ready) {
        int second = owner->property.current.fields.second;
        int first = owner->property.current.fields.first;
        local.next.fields.first = first;
        unsigned char kind = owner->property.current.kind;
        local.next.fields.second = second;
        local.next.kind = kind;
        local.next.enabled = 1;
        func_089A2B90(&owner->property, &local.next);
    }
}
