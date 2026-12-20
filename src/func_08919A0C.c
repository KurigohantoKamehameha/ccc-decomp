struct V { float x, y, z; };
float Vfpu_Sqrtf(float); float sceVfpuScalarAtan2(float, float);
float func_08919A0C(struct V *v){ return sceVfpuScalarAtan2(-v->y, Vfpu_Sqrtf(v->x * v->x + v->z * v->z)); }
