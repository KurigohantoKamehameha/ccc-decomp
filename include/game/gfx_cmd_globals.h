#ifndef GAME_GFX_CMD_GLOBALS_H
#define GAME_GFX_CMD_GLOBALS_H

#include "game/ref.h"
#include "game/color.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_CurrentBlend;
extern int g_CurrentTexture;
extern int g_CurrentTextureId;
extern REF(char) g_GfxCmdBuffer;
extern int g_GfxCmdBufferSize;
extern int g_GfxCmdBufferUsed;
extern Rgba g_RecolorColor;
#ifdef __cplusplus
}
#endif

#endif
