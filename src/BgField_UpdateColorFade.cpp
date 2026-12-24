#include "game/bg_field.h"

extern "C" {
void BgField_SetModelsColor(BgField *, int);

void BgField_UpdateColorFade(BgField *o)
{
    if (o->colorDuration) {
        if (o->colorTime != o->colorDuration) {
            unsigned r = (int)((float)(unsigned)(o->colorFrom & 0xFF) +
                               (float)(int)((o->colorTo & 0xFF) - (o->colorFrom & 0xFF)) / (float)o->colorDuration *
                                   (float)o->colorTime) &
                         0xFF;
            unsigned g = (int)((float)(unsigned)((o->colorFrom >> 8) & 0xFF) +
                               (float)(int)(((o->colorTo >> 8) & 0xFF) - ((o->colorFrom >> 8) & 0xFF)) /
                                   (float)o->colorDuration * (float)o->colorTime) &
                         0xFF;
            unsigned b = (int)((float)(unsigned)((o->colorFrom >> 16) & 0xFF) +
                               (float)(int)(((o->colorTo >> 16) & 0xFF) - ((o->colorFrom >> 16) & 0xFF)) /
                                   (float)o->colorDuration * (float)o->colorTime) &
                         0xFF;
            unsigned a = (int)((float)(unsigned)((o->colorFrom >> 24) & 0xFF) +
                               (float)(int)(((o->colorTo >> 24) & 0xFF) - ((o->colorFrom >> 24) & 0xFF)) /
                                   (float)o->colorDuration * (float)o->colorTime) &
                         0xFF;
            unsigned col = (g << 8) | r;
            col |= a << 24;
            col |= b << 16;
            BgField_SetModelsColor(o, col);
        }
        o->colorTime = o->colorTime + 1;
        {
            int neg = o->colorDuration < 0;
            o->colorTime = neg ? 0 : (o->colorTime < o->colorDuration ? o->colorTime : o->colorDuration);
        }
    }
}
}
