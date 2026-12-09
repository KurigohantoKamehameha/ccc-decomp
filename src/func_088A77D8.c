#include "game/save.h"
extern void *g_Sound;
void Sound_PlayVoice(void *, char *, unsigned char, int, void *, int);
void func_088A77D8(void){ int id = 0x2A61; int z = 0; if (g_Save.f24 == 20) id = 0x2A62; Sound_PlayVoice(g_Sound, (char *)id, 1, z, 0, 0x7F); }
