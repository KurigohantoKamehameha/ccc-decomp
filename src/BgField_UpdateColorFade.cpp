#include "game/bg_field.h"

extern "C" {
void BgField_SetModelsColor(BgField *, int);

void BgField_UpdateColorFade(BgField *bgField)
{
    if (bgField->colorDuration) {
        if (bgField->colorTime != bgField->colorDuration) {
            unsigned r = (int)((float)(unsigned)(bgField->colorFrom & 0xFF) +
                               (float)(int)((bgField->colorTo & 0xFF) - (bgField->colorFrom & 0xFF)) / (float)bgField->colorDuration *
                                   (float)bgField->colorTime) &
                         0xFF;
            unsigned g = (int)((float)(unsigned)((bgField->colorFrom >> 8) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 8) & 0xFF) - ((bgField->colorFrom >> 8) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned b = (int)((float)(unsigned)((bgField->colorFrom >> 16) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 16) & 0xFF) - ((bgField->colorFrom >> 16) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned a = (int)((float)(unsigned)((bgField->colorFrom >> 24) & 0xFF) +
                               (float)(int)(((bgField->colorTo >> 24) & 0xFF) - ((bgField->colorFrom >> 24) & 0xFF)) /
                                   (float)bgField->colorDuration * (float)bgField->colorTime) &
                         0xFF;
            unsigned col = (g << 8) | r;
            col |= a << 24;
            col |= b << 16;
            BgField_SetModelsColor(bgField, col);
        }
        bgField->colorTime = bgField->colorTime + 1;
        {
            int neg = bgField->colorDuration < 0;
            bgField->colorTime = neg ? 0 : (bgField->colorTime < bgField->colorDuration ? bgField->colorTime : bgField->colorDuration);
        }
    }
}
}
