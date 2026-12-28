#ifndef GAME_INT_RING_FUNCS_H
#define GAME_INT_RING_FUNCS_H

typedef struct IntRing IntRing;

#ifdef __cplusplus
extern "C" {
#endif
void IntRing_Clear(void *intRing);
void *IntRing_Ctor(void *intRing);
void IntRing_Dtor(IntRing *intRing, int flag);
int IntRing_Get(IntRing *intRing, int *out, unsigned int index);
int IntRing_GetOffset(IntRing *intRing);
int IntRing_GetSize(IntRing *intRing);
int IntRing_NewOrFail(IntRing *intRing, int size);
void IntRing_RotateBack(IntRing *intRing);
void IntRing_RotateForward(IntRing *intRing);
int IntRing_Set(IntRing *intRing, int *value, int index);
#ifdef __cplusplus
}
#endif

#endif
