#include "game/field_obj.h"
struct S2;
struct S2 { char pad0[0x1C]; unsigned short refCount; };
extern "C" int EffectLists_GetCurrent();
extern "C" FieldObj* EffectList_New(int, int, int, S2*, int);
extern "C" void* EffectLists_NewEffect(int p0, int p1, S2* p2, int p3){ int r0 = EffectLists_GetCurrent(); FieldObj* r1 = EffectList_New(r0, p0, p1, p2, p3); if (r1 == 0) { return r1; } r1->attachActorId = -1; r1->attachBone = -1; p2->refCount = (p2->refCount + 1); return r1; }
