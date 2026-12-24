#include "game/character_assets.h"

extern "C" int memset(CharacterAssets*, int, int);
extern "C" void* MainMenuPacks_Ctor(CharacterAssets* p0){ p0->playerId = -1; p0->partnerId = -1; p0->state = 0; memset(p0, 0, 0x80); memset((CharacterAssets*)((char*)p0 + 128), 0, 0x80); memset((CharacterAssets*)((char*)p0 + 256), 0, 0x80); memset((CharacterAssets*)((char*)p0 + 384), 0, 0x80); return p0; }
