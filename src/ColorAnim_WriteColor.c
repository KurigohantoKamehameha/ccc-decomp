#include "game/color_anim.h"

typedef struct {
    int f00;
    float f04;
} Info;

typedef struct {
    int f00;
    float f04;
    float f08;
    float f0C;
    float f10;
} Key;
typedef struct {
    char pad00[0x28];
    unsigned char f28;
    unsigned char f29;
} Track;
extern Track *ColorAnim_FindKeys(ColorAnim *, int, Key **, Key **);
extern float func_089991EC(float);
extern void Math_Lerp(float *, float, float, float);
void ColorAnim_WriteColor(ColorAnim *a0, int a1, unsigned int *dst, float time) {
    float rgba[4];
    Key *k0;
    Key *k1;
    float step;
    Track *tr;
    float t;
    float z = 0.0f; step = ((Info *)a0->data)->f04; rgba[0] = z; rgba[1] = z; rgba[2] = z; rgba[3] = z;
    k0 = 0;
    k1 = 0;
    tr = ColorAnim_FindKeys(a0, a1, &k0, &k1);
    if (!tr || !k0 || !k1) {
        return;
    }
    t = func_089991EC((float)k1->f00 * step - time - step);
    if (t != 0.0f) {
        t /= step;
    }
    if (tr->f28) {
        if (k0->f04 != k1->f04) {
            Math_Lerp(&rgba[1], k0->f04, k1->f04, t);
        } else {
            rgba[1] = k0->f04;
        }
        if (k0->f08 != k1->f08) {
            Math_Lerp(&rgba[2], k0->f08, k1->f08, t);
        } else {
            rgba[2] = k0->f08;
        }
        if (k0->f0C != k1->f0C) {
            Math_Lerp(&rgba[3], k0->f0C, k1->f0C, t);
        } else {
            rgba[3] = k0->f0C;
        }
    } else {
        rgba[1] = (float)(*dst & 0xFFU) / 255.0f;
        rgba[2] = (float)((*dst & 0xFF00U) >> 8) / 255.0f;
        rgba[3] = (float)((*dst & 0xFF0000U) >> 16) / 255.0f;
    }
    if (tr->f29) {
        if (k0->f10 != k1->f10) {
            Math_Lerp(&rgba[0], k0->f10, k1->f10, t);
        } else {
            rgba[0] = k0->f10;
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
