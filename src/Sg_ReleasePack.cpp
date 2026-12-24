#include "game/screen_state.h"
#include "game/sg.h"
#include "game/pak_funcs.h"
#include "game/sg_funcs.h"
extern "C" char s_pack_sg_pak[];
extern "C" const ScreenStateFunc Sg_Finish_method;

void Sg_ReleasePack(Sg *sg)
{
    Pak_Release((int)((&s_pack_sg_pak)));
    Sg_SetState(&sg->state, Sg_Finish_method, 0);
}
