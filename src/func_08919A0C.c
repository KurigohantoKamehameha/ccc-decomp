struct V { float x, y, z; };
float func_08999498(float); float sceVfpuScalarAtan2(float, float);
float func_08919A0C(struct V *v){ return sceVfpuScalarAtan2(-v->y, func_08999498(v->x * v->x + v->z * v->z)); }
