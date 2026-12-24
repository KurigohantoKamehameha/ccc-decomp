#include "game/battle.h"

extern "C" int g_Sound;
extern "C" int Sound_IsStreamPlaying(int, int);
extern "C" int Sound_StopVoice(int, int, int);
extern "C" void Battle_StopVoice(Battle* p0){ int r0 = Sound_IsStreamPlaying(g_Sound, 0x1); if (!(r0 == 0)) { Sound_StopVoice(g_Sound, 0x1, 0); } p0->startVoice = -1; return; }
