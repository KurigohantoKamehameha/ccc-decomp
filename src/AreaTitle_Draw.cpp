#include "game/layout.h"

typedef struct Obj { char pad00[0x50]; Layout layout; } Obj;
extern "C" void Layout_Draw(Layout *);
extern "C" void AreaTitle_Draw(Obj *o) { Layout_Draw(&o->layout); }
