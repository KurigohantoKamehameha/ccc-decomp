#include "game/trail_funcs.h"

extern "C" {
void Trail_Draw(void *o, float x, float y, unsigned char a, int b, unsigned char c, void *d)
{
    Trail_AddPoint((Trail *)o, (float *)b, x, y);
    Trail_DrawStrip((Trail *)o, c, a, (unsigned char *)d);
}
}
