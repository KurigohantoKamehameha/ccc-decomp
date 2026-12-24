#include "game/scroll_bar.h"

extern "C" int ScrollBarState_Init(ScrollBar*);
extern "C" void* ScrollBar_Ctor(ScrollBar* p0){ ScrollBarState_Init(p0); ScrollBarState_Init((ScrollBar*)((char*)p0 + 64)); p0->hasSaved = 0; return p0; }
