struct V { float x, y, z; };
extern "C" void sceVfpuScalarAtan2(float, float);
extern "C" void func_08919A54(struct V *v){ sceVfpuScalarAtan2(v->x, v->z); }
