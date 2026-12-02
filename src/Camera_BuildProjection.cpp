struct Vec4 { float x, y, z, w; };
struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_08999570(float*, float, float, float, float);
extern "C" void func_089994E4(float*, const Vec4*, const Vec4*, const Vec4*);
extern "C" void func_08998CE0(float*, const float*, float);
extern "C" void Camera_BuildProjection(Camera*);
extern "C" void func_088F2D34(Camera*);
extern "C" void Camera_BuildProjection(Camera* c){ float m[16]; func_08999570(m, c->fov, (float)c->width / (float)c->height, c->znear, c->zfar); memcpy(c->proj, m, 0x40); }
