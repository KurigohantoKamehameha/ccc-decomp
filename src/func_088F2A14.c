typedef struct Cam {
    int f0, f4, f8, fC, f10;
    char p14[0x3C];
    float f50;
    char p54[0x21C];
    float f270, f274;
    char p278[8];
    float f280, f284;
    char p288[8];
    char f290[0x10];
    char f2A0[0x10];
    float f2B0, f2B4;
    char p2B8[8];
    float f2C0, f2C4, f2C8;
} Cam;
void *memset(void *, int, unsigned int);
void Camera_SetFov(Cam *, float);
Cam *func_088F2A14(Cam *c)
{
    c->f0 = 0;
    c->f4 = 0;
    c->f8 = 0;
    {
        char *p = c->f290;
        char *q = c->f2A0;
        c->f2B0 = 0.0f;
        c->f2B4 = 0.0f;
        memset(p, 0, 0x10);
        memset(q, 0, 0x10);
    }
    c->f2C0 = c->f2C4 = c->f2C8 = 1.0f;
    c->f50 = 0.0f;
    c->fC = 480;
    c->f10 = 272;
    Camera_SetFov(c, 0.7853982f);
    c->f270 = c->f274 = 0.0f;
    c->f280 = c->f284 = 0.0f;
    return c;
}
