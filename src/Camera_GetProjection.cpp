#include "game/vec.h"

struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };
extern "C" void Camera_BuildProjection(Camera*);
extern "C" float* Camera_GetProjection(Camera* c){ if (c->dirty & 1) { Camera_BuildProjection(c); c->dirty = (c->dirty & ~1) | 0x40; } return c->proj; }
