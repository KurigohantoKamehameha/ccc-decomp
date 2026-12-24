#include "game/color_anim.h"
#include "game/anim_timing.h"

extern "C" {
typedef struct Key
{
    int frame;
    float r;
    float g;
    float b;
    float a;
} Key;

typedef struct Track
{
    char pad00[0x28];
    unsigned char hasColor;
    unsigned char hasAlpha;
} Track;

extern Track *ColorAnim_FindKeys(ColorAnim *, int, Key **, Key **);
extern float Vfpu_Fabsf(float);
extern void Math_Lerp(float *, float, float, float);

void ColorAnim_WriteColor(ColorAnim *colorAnim, int a1, unsigned int *dst, float time)
{
    float rgba[4];
    Key *k0;
    Key *k1;
    float step;
    Track *tr;
    float t;
    float z = 0.0f;
    step = ((AnimTiming *)colorAnim->data)->frameTime;
    rgba[0] = z;
    rgba[1] = z;
    rgba[2] = z;
    rgba[3] = z;
    k0 = 0;
    k1 = 0;
    tr = ColorAnim_FindKeys(colorAnim, a1, &k0, &k1);
    if (!tr || !k0 || !k1) {
        return;
    }
    t = Vfpu_Fabsf((float)k1->frame * step - time - step);
    if (t != 0.0f) {
        t /= step;
    }
    if (tr->hasColor) {
        if (k0->r != k1->r) {
            Math_Lerp(&rgba[1], k0->r, k1->r, t);
        } else {
            rgba[1] = k0->r;
        }
        if (k0->g != k1->g) {
            Math_Lerp(&rgba[2], k0->g, k1->g, t);
        } else {
            rgba[2] = k0->g;
        }
        if (k0->b != k1->b) {
            Math_Lerp(&rgba[3], k0->b, k1->b, t);
        } else {
            rgba[3] = k0->b;
        }
    } else {
        rgba[1] = (float)(*dst & 0xFFU) / 255.0f;
        rgba[2] = (float)((*dst & 0xFF00U) >> 8) / 255.0f;
        rgba[3] = (float)((*dst & 0xFF0000U) >> 16) / 255.0f;
    }
    if (tr->hasAlpha) {
        if (k0->a != k1->a) {
            Math_Lerp(&rgba[0], k0->a, k1->a, t);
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
