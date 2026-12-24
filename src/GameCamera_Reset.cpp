struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
extern "C" {
struct Cam { char p[0x48]; int f48; int f4C; char cam[0x2E0]; V f330, f340, f350; char q[0x20]; V f380; float f390, f394, f398; int f39C, f3A0; float f3A4, f3A8, f3AC, f3B0, f3B4; int f3B8, f3BC; V f3C0; int f3D0, f3D4, f3D8, f3DC, f3E0; float f3E4; int f3E8, f3EC, f3F0, f3F4; char r[0x48]; int f440, f444, f448[8]; float f468[8]; char t[0x50]; int f4D8; char u[0x24]; int f500; char v[0x20]; unsigned char f524; char w[0x1B]; float f540, f544; int f548; char x[0xC]; float f558; int f55C; unsigned char f560, f561; };
void Camera_SetUp(void *, const V *);
void Camera_SetNear(void *, float);
void Camera_SetFar(void *, float);
void GameCamera_SetFov(void *, float);
void GameCamera_SetMode(void *, int, int);
}
extern "C" void GameCamera_Reset(Cam *cam)
{
    cam->f340 = V(0, 0, 0);
    cam->f330 = V(0, 0, 0);
    cam->f380 = V(0, 0, 0);
    cam->f350 = V(0, 1.0f, 0);
    Camera_SetUp(cam->cam, &cam->f350);
    Camera_SetNear(cam->cam, 0.4f);
    Camera_SetFar(cam->cam, 10000.0f);
    GameCamera_SetFov(cam, 0.78539819f);
    cam->f3A4 = 0.25f;
    cam->f48 = 0;
    cam->f390 = 8.0f;
    cam->f394 = 8.0f;
    cam->f398 = 5.0f;
    cam->f3A8 = 0;
    cam->f3AC = 360.0f;
    cam->f3B0 = 0;
    cam->f3B8 = 0;
    cam->f3B4 = 0;
    cam->f380.y = 3.14159274f;
    cam->f500 = -1;
    GameCamera_SetMode(cam, 1, 0);
    cam->f3DC = 0;
    cam->f3F4 = -1;
    cam->f440 = -1;
    cam->f4D8 = 0;
    cam->f3BC = 0;
    cam->f3C0 = V(0, 0, 0);
    cam->f3D0 = 0;
    cam->f3E8 = 0;
    cam->f3E4 = 0;
    cam->f444 = -1;
    for (unsigned int i = 0; i < 8; ++i)
        cam->f448[i] = -1;
    for (unsigned int i = 0; i < 8; i++)
        cam->f468[i] = 0.25f;
    cam->f540 = 0;
    cam->f544 = 0;
    cam->f548 = 0;
    cam->f558 = 0;
    cam->f55C = 0;
    cam->f561 = 0;
    cam->f524 = 0;
    cam->f3D8 = 0;
}
