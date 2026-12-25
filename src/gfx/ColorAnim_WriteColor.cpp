#include "game/color_anim.h"
#include "game/anim_timing.h"
#include "game/math_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern ColorAnimTrack *ColorAnim_FindKeys(ColorAnim *, int, ColorAnimKey **, ColorAnimKey **);

void ColorAnim_WriteColor(ColorAnim *colorAnim, int id, unsigned int *dst, float time)
{
    float rgba[4];
    ColorAnimKey *k0;
    ColorAnimKey *k1;
    float step;
    ColorAnimTrack *track;
    float ratio;
    float zero = 0.0f;
    step = ((AnimTiming *)colorAnim->data)->frameTime;
    rgba[0] = zero;
    rgba[1] = zero;
    rgba[2] = zero;
    rgba[3] = zero;
    k0 = 0;
    k1 = 0;
    track = ColorAnim_FindKeys(colorAnim, id, &k0, &k1);
    if (!track || !k0 || !k1) {
        return;
    }
    ratio = Vfpu_Fabsf((float)k1->frame * step - time - step);
    if (ratio != 0.0f) {
        ratio /= step;
    }
    if (track->hasColor) {
        if (k0->r != k1->r) {
            Math_Lerp(&rgba[1], k0->r, k1->r, ratio);
        } else {
            rgba[1] = k0->r;
        }
        if (k0->g != k1->g) {
            Math_Lerp(&rgba[2], k0->g, k1->g, ratio);
        } else {
            rgba[2] = k0->g;
        }
        if (k0->b != k1->b) {
            Math_Lerp(&rgba[3], k0->b, k1->b, ratio);
        } else {
            rgba[3] = k0->b;
        }
    } else {
        rgba[1] = (float)(*dst & 0xFFU) / 255.0f;
        rgba[2] = (float)((*dst & 0xFF00U) >> 8) / 255.0f;
        rgba[3] = (float)((*dst & 0xFF0000U) >> 16) / 255.0f;
    }
    if (track->hasAlpha) {
        if (k0->a != k1->a) {
            Math_Lerp(&rgba[0], k0->a, k1->a, ratio);
        } else {
            rgba[0] = k0->a;
        }
        rgba[0] = 1.0f - rgba[0];
    } else {
        rgba[0] = (float)((*dst & 0xFF000000U) >> 24) / 255.0f;
    }
    if (dst) {
        *dst = (((unsigned int)(unsigned char)(int)(rgba[0] * 255.0f) & 0xFF) << 24) |
               (((unsigned int)(unsigned char)(int)(rgba[3] * 255.0f) & 0xFF) << 16) |
               (((unsigned int)(unsigned char)(int)(rgba[2] * 255.0f) & 0xFF) << 8) |
               ((unsigned int)(unsigned char)(int)(rgba[1] * 255.0f) & 0xFF);
    }
}
}
