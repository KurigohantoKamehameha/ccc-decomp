#include "game/title_screen.h"
#include "game/title_funcs.h"

void Title_StartFade(Title *title, int fadeFrom, int fadeTo, int fadeFrames)
{
    title->fadeFrom = fadeFrom;
    title->fadeTo = fadeTo;
    title->fadeFrame = 0;
    title->fadeFrames = fadeFrames;
}
