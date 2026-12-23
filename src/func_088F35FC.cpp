extern "C" float* Camera_GetProjection(void*);
extern "C" void func_088E3224(float*);
extern "C" void func_088F35FC(void* c){ func_088E3224(Camera_GetProjection(c)); }
