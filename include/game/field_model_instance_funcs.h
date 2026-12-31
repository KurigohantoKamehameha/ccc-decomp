#ifndef GAME_FIELD_MODEL_INSTANCE_FUNCS_H
#define GAME_FIELD_MODEL_INSTANCE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void *FieldModelInstance_Ctor(void *instance, int b, int c, int d);
void FieldModelInstance_Dtor(Addr instance, int flags);
#ifdef __cplusplus
}
#endif

#endif
