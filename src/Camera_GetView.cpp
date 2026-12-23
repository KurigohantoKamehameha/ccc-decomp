#include "game/vec.h"

struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };
extern "C" void Camera_BuildView(Camera*);
extern "C" float* Camera_GetView(Camera* c){ if (c->dirty & 2) { Camera_BuildView(c); c->dirty = (c->dirty & ~2) | 0x44; } return c->view; }
