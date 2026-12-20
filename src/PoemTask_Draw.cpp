extern "C" {
#include "game/layout.h"
}

extern "C" void Layout_Draw(void *);
struct S {
    char pad[0x50];
    Layout layout;
};

extern "C" void PoemTask_Draw(S* s)
{
    Layout_Draw(&s->layout);
}
