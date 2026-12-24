#ifndef GAME_INT_RING_FUNCS_H
#define GAME_INT_RING_FUNCS_H

typedef struct IntRing IntRing;

#ifdef __cplusplus
extern "C" {
#endif
void IntRing_Clear(void *arg0);
void *IntRing_Ctor(void *arg0);
void IntRing_Dtor(IntRing *intRing, int f);
int IntRing_Get(IntRing *intRing, int *out, unsigned int i);
int IntRing_GetOffset(IntRing *intRing);
int IntRing_GetSize(IntRing *intRing);
int IntRing_NewOrFail(IntRing *intRing, int p1);
void IntRing_RotateBack(IntRing *intRing);
void IntRing_RotateForward(IntRing *intRing);
int IntRing_Set(IntRing *intRing, int *p1, int p2);
#ifdef __cplusplus
}
#endif

#endif
