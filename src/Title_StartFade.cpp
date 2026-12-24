#include "game/title_screen.h"

extern "C" void Title_StartFade(Title* p0, int p1, int p2, int p3){ p0->fadeFrom = p1; p0->fadeTo = p2; p0->fadeFrame = 0; p0->fadeFrames = p3; }
