#include "game/battle.h"

extern "C" int g_Sound;
extern "C" int Sound_IsStreamPlaying(int, int);
extern "C" int Battle_IsStartVoicePlaying(Battle* p0){ if (!(p0->startVoice == -1)) { int r0 = Sound_IsStreamPlaying(g_Sound, 0x1); if (r0 != 0) { return 0x1; } p0->startVoice = -1; return 0; } return 0; }
