extern "C" {
void Pak_Release(int);
}
#include "game/sg.h"
extern "C" char s_pack_sg_pak[];
extern "C" char Sg_Finish_method[];
extern "C" int Sg_SetState(void *, void*, int);
extern "C" int Sg_ReleasePack(Sg *p0){ Pak_Release((int)((&s_pack_sg_pak))); int r1 = Sg_SetState(((char *)&p0->state), (&Sg_Finish_method), 0); return r1; }
