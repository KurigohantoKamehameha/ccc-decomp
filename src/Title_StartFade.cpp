#include "game/title_screen.h"

extern "C" void Title_StartFade(Title *title, int fadeFrom, int fadeTo, int fadeFrames)
{
    title->fadeFrom = fadeFrom;
    title->fadeTo = fadeTo;
    title->fadeFrame = 0;
    title->fadeFrames = fadeFrames;
}
