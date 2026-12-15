struct Vec4 { float x, y, z, w; };
struct M { float m[16]; };
struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; M rot; };
extern "C" float *Camera_GetView(Camera *c);
extern "C" void func_08919E88(M *, M *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" M *func_088F2E30(Camera *c)
{
    Camera_GetView(c);
    if (c->dirty & 4) {
        M t;
        memcpy(&c->rot, c->view, sizeof(M));
        c->rot.m[12] = 0.0f;
        c->rot.m[13] = 0.0f;
        c->rot.m[14] = 0.0f;
        func_08919E88(&t, &c->rot);
        c->rot = t;
        c->dirty &= ~4;
    }
    return &c->rot;
}
