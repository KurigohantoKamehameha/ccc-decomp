#include "game/vec.h"

extern "C" {
struct S { int f0; int f4; int f8; int fC; int f10; char pad14[0x48]; unsigned char f5C; char pad5D[0x3]; int f60; unsigned char f64; char pad65[0x3]; int f68; int f6C; int f70; float f74; float f78; float f7C; float f80; float f84; float f88; float f8C; int f90; int f94; char pad98[0x50]; int fE8; int fEC; int fF0; int fF4; int fF8; int fFC; int f100; int f104; int f108; char pad10C[0x101C]; int f1128; char pad112C[0x88]; int f11B4; int f11B8; int f11BC; int f11C0; int f11C4; int f11C8; int f11CC; int f11D0; int f11D4; int f11D8; int f11DC; int f11E0; char pad11E4[0x4]; int f11E8; int f11EC; int f11F0; int f11F4; int f11F8; int f11FC; int f1200; int f1204; int f1208; int f120C; int f1210; int f1214; int f1218; int f121C; int f1220; int f1224; int f1228; int f122C; int f1230; int f1234; int f1238; int f123C; int f1240; int f1244; char pad1248[0x10]; int f1258; int f125C; int f1260; int f1264; int f1268; int f126C; int f1270; int f1274; int f1278; char pad127C[0x4]; Vec3WA f1280; unsigned char f1290; unsigned char f1291; char pad1292[0x12]; unsigned char f12A4; char pad12A5[0x3]; int f12A8; int f12AC; int f12B0; int f12B4; int f12B8; int f12BC; int f12C0; unsigned char f12C4; char pad12C5[0x3]; int f12C8; int f12CC; int f12D0; int f12D4; int f12D8; int f12DC; float f12E0; int f12E4; char pad12E8[0x8]; int f12F0; char pad12F4[0xC]; int f1300; char pad1304[0x70]; int f1374; int f1378; int f137C; int f1380; int f1384; char pad1388[0x8]; };
int *Mem_New(int); void Layout_Init(int *); void func_08843C94(S *, int);
struct Al { };
inline int *Nw(const Al &, int n) { return Mem_New(n); }
inline void Li2(int *p, int n, const Al &a) { *p = 0; int k = n; int *q = Nw(Al(), k); q[0] = (int)q; q[1] = (int)q; *p = (int)q; }
inline void Li(int *p, int n) { Li2(p, n, Al()); }
inline void SetV(Vec3WA &o, float x, float y, float z) { Vec3WA t; t.x = x; t.y = y; t.z = z; o = t; }
inline Vec3WA Vz(float x, float y, float z) { Vec3WA t; t.x = x; t.y = y; t.z = z; return t; }
inline void Vs(Vec3WA *q) { Vec3WA t; t.x = t.y = t.z = 0.0f; *q = t; }
inline void Vr(Vec3WA &q) { Vec3WA t; t.x = t.y = t.z = 0.0f; q = t; }
struct Q { int n; char p[0x18]; Vec3WA v; };
inline void Vx(int *p, int n) { Q *q = (Q *)p; q->n = n; Vec3WA t; t.x = t.y = t.z = 0.0f; q->v = t; }
S *func_08844AE8(S *s, int arg)
{
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = 0;
    s->fC = 0;
    s->f10 = 0;
    s->f5C = 0;
    s->f60 = -1;
    s->f64 = 0;
    s->f68 = s->f6C = 0;
    s->f70 = 0;
    s->f74 = s->f78 = 0.0f;
    s->f7C = s->f80 = s->f84 = s->f88 = 0.0f;
    s->f90 = s->f94 = 0;
    s->f8C = -1.0f;
    Li(&s->fE8, 0x2C);
    s->fF4 = s->fEC = 0;
    s->fF0 = -1;
    s->fF8 = s->fFC = s->f100 = -1;
    s->f104 = 0;
    s->f1128 = s->f108 = 0;
    s->f11B4 = s->f11B8 = s->f11BC = s->f11C0 = s->f11C4 = s->f11C8 = s->f11CC = s->f11D0 = 0;
    Li(&s->f11D4, 0x6C);
    Li(&s->f11D8, 0x1C);
    Li(&s->f11DC, 0x20);
    Li(&s->f11E0, 0x18);
    Li(&s->f11E8, 0x14);
    Li(&s->f11EC, 0x18);
    Li(&s->f11F0, 0x34);
    Li(&s->f11F4, 0x18);
    Li(&s->f11F8, 0x18);
    Li(&s->f11FC, 0x14);
    Li(&s->f1200, 0x14);
    Li(&s->f1204, 0x18);
    Li(&s->f1208, 0x18);
    Li(&s->f120C, 0x14);
    Li(&s->f1210, 0x14);
    Li(&s->f1214, 0x1C);
    Li(&s->f1218, 0x14);
    Li(&s->f121C, 0x20);
    Li(&s->f1220, 0x18);
    Li(&s->f1224, 0x18);
    Li(&s->f1228, 0x18);
    Li(&s->f122C, 0x14);
    Li(&s->f1230, 0x24);
    Li(&s->f1234, 0x1C);
    Li(&s->f1238, 0x1C);
    Li(&s->f123C, 0x20);
    Li(&s->f1240, 0x74);
    Li(&s->f1244, 0x18);
s->f1258 = 0; Li(&s->f125C, 0x50); Vec3WA *bq = &s->f1280; s->f1268 = s->f126C = s->f1270 = s->f1274 = s->f1278 = -1; s->f1260 = -1; s->f1264 = 0; Vs(bq);    s->f1290 = 1;
    s->f1291 = 0;
    s->f12A8 = -1;
    s->f12AC = s->f12B0 = s->f12B4 = -1;
    s->f12A4 = 0;
    s->f12B8 = s->f12BC = 0;
    s->f12C4 = s->f12C0 = 0;
    s->f12E4 = 0;
    s->f12C8 = s->f12CC = s->f12D0 = s->f12D4 = s->f12D8 = s->f12DC = 0;
    s->f12E0 = 0.0f;
    s->f12F0 = 0;
    Layout_Init(&s->f1300);
    s->f1374 = 0;
    Li(&s->f1378, 0xC);
    Li(&s->f137C, 0x1C);
    s->f1380 = 0;
    s->f1384 = -1;
    func_08843C94(s, arg);
    return s;
}
}
