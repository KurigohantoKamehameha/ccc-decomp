#include "game/save.h"
struct S1 { char pad0[0x20]; short f20; short f22; };
extern "C" char s_player[];
extern "C" int Actor_FindByName(void*);
extern "C" int Actor_SetAccessoryFlags(int, int, int);
extern "C" void Player_SetAccessoryFlags(int accessoryFlags, int p1)
{
    int result = Actor_FindByName((&s_player));
    if (result != 0) {
        Actor_SetAccessoryFlags(result, accessoryFlags, p1);
    }
    g_Save.accessoryFlags = accessoryFlags;
    g_Save.accessoryFlags2 = p1;
}
