#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CA18[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void func_0889C9E0(void *, int);
extern "C" void SgScreen_Dtor(void *, int);
extern "C" void func_088A3DE8(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void FadeRect_Dtor(void *, int);
extern "C" void Event_ClearCurrentBusy(void *);
extern "C" void List_Release(void *, int);
extern "C" void SgState_Dtor(void *, int);
extern "C" void IntRing_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void Sg_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CA18; Event_ClearCurrentBusy(D_08A2CA18); IntRing_Dtor(((char *)t + 0x36D0), 2); IntRing_Dtor(((char *)t + 0x36C0), 2); IntRing_Dtor(((char *)t + 0x36B0), 2); IntRing_Dtor(((char *)t + 0x36A0), 2); func_088A3DE8(((char *)t + 0x35A0), 2); func_0889C9E0(((char *)t + 0x310), 2); FadeRect_Dtor(((char *)t + 0x2E0), 2); SgScreen_Dtor(((char *)t + 0x2C0), 2); Layout_Dtor(((char *)t + 0x260), 2); SgState_Dtor(((char *)t + 0x230), 2); Layout_Delete(((char *)t + 0x1D0), 2); Layout_Delete(((char *)t + 0x170), 2); Layout_Delete(((char *)t + 0x110), 2); Layout_Delete(((char *)t + 0xB0), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
