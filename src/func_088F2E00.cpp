struct Vec4 { float x, y, z, w; };
struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; char pad[0xC0 - 0x50]; float fC0; float fC4; float fC8; };
extern "C" float* func_088F2CE4(Camera*);
extern "C" void sceVfpuScalarAtan2(float, float);
extern "C" void func_088F2E00(Camera* c){ func_088F2CE4(c); sceVfpuScalarAtan2(c->fC0, c->fC8); }
