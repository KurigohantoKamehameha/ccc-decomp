#include "game/field_scene.h"

struct S { int w[35]; };

void FieldScene_SetBattleParam(struct FieldScene *o, struct S *s){ (*(struct S *)&o->battleId) = *s; }
