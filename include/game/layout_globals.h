#ifndef GAME_LAYOUT_GLOBALS_H
#define GAME_LAYOUT_GLOBALS_H

#include "game/ref.h"
#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
extern REF(void) g_LayoutCamera;
extern Mat44A g_LayoutCameraMatrix;
extern unsigned int g_LayoutFadeActive;
extern unsigned int g_LayoutFadedOut;
extern unsigned int g_LayoutFadingOut;
extern unsigned int g_LayoutHidden;
extern float g_LayoutTextOffsetY;
extern Vec2 g_LayoutTextScale;
extern unsigned int g_PartOffset;
extern unsigned int g_PartOverrideColor;
extern unsigned int g_PartOverrideRgb;
extern unsigned int g_PartPulse;
extern Vec3A g_ScreenCenter;
extern unsigned int g_LayoutUseKeyOffsets;
extern unsigned int g_PartUseKeyOffsets;
extern unsigned int g_PartBlendOverride;
#ifdef __cplusplus
}
#endif

#endif
