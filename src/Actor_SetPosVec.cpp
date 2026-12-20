struct V { float x, y, z; };
extern "C" void Actor_SetPos(void *, float, float, float);
extern "C" void Actor_SetPosVec(void *a, struct V *v){ Actor_SetPos(a, v->x, v->y, v->z); }
