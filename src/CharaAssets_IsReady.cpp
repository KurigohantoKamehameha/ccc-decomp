#include "game/character_assets.h"

extern "C" int CharaAssets_IsReady(CharacterAssets* p0){  return ((unsigned int)(p0->state ^ 0x4) < 1); }
