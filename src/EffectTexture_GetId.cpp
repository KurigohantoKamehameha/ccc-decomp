#include "game/effect_texture.h"

extern "C" signed char EffectTexture_GetId(EffectTexture *effectTexture)
{
    return effectTexture->id;
}
