#include "game/vec.h"
#include "game/field_obj.h"
void FieldObj_StartMove(struct FieldObj *o, struct Vec3W *v, int x){ (*(Vec3W *)&o->fadeFrom) = (*(Vec3W *)&o->position); (*(Vec3W *)&o->fadeTo) = *v; o->fadeTime = 0; o->fadeDuration = x; }
