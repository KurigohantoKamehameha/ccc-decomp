struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
extern "C" {
struct Cam { char p[0x48]; int f48; int f4C; char cam[0x2E0]; V f330, f340, f350; char q[0x20]; V f380; float f390, f394, f398; int f39C, f3A0; float f3A4, f3A8, f3AC, f3B0, f3B4; int f3B8, f3BC; V f3C0; int f3D0, f3D4, f3D8, f3DC, f3E0; float f3E4; int f3E8, f3EC, f3F0, f3F4; char r[0x48]; int f440, f444, f448[8]; float f468[8]; char t[0x50]; int f4D8; char u[0x24]; int f500; char v[0x20]; unsigned char f524; char w[0x1B]; float f540, f544; int f548; char x[0xC]; float f558; int f55C; unsigned char f560, f561; };
void Camera_SetUp(void *, const V *);
void Camera_SetNear(void *, float);
void Camera_SetFar(void *, float);
void GameCamera_SetFov(void *, float);
void GameCamera_SetMode(void *, int, int);
}
extern "C" void GameCamera_Reset(Cam *s)
{
    s->f340 = V(0, 0, 0);
    s->f330 = V(0, 0, 0);
    s->f380 = V(0, 0, 0);
    s->f350 = V(0, 1.0f, 0);
    Camera_SetUp(s->cam, &s->f350);
    Camera_SetNear(s->cam, 0.4f);
    Camera_SetFar(s->cam, 10000.0f);
    GameCamera_SetFov(s, 0.78539819f);
    s->f3A4 = 0.25f;
    s->f48 = 0;
    s->f390 = 8.0f;
    s->f394 = 8.0f;
    s->f398 = 5.0f;
    s->f3A8 = 0;
    s->f3AC = 360.0f;
    s->f3B0 = 0;
    s->f3B8 = 0;
    s->f3B4 = 0;
    s->f380.y = 3.14159274f;
    s->f500 = -1;
    GameCamera_SetMode(s, 1, 0);
    s->f3DC = 0;
    s->f3F4 = -1;
    s->f440 = -1;
    s->f4D8 = 0;
    s->f3BC = 0;
    s->f3C0 = V(0, 0, 0);
    s->f3D0 = 0;
    s->f3E8 = 0;
    s->f3E4 = 0;
    s->f444 = -1;
    for (unsigned int i = 0; i < 8; ++i)
        s->f448[i] = -1;
    for (unsigned int i = 0; i < 8; i++)
        s->f468[i] = 0.25f;
    s->f540 = 0;
    s->f544 = 0;
    s->f548 = 0;
    s->f558 = 0;
    s->f55C = 0;
    s->f561 = 0;
    s->f524 = 0;
    s->f3D8 = 0;
}
