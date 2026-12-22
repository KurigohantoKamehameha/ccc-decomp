struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct Cam { char p[0x48]; int f48; char p1[0x2D4]; int f320, f324; char p2[8]; V f330, f340; char p3[0x34]; float f384; char p4[0x30]; int f3B8, f3BC; char p5[0x10]; int f3D0, f3D4, f3D8; char p6[0x14]; int f3F0; char p7[0x1C]; int f410; char p8[0x2C]; int f440, f444; char p9[0x98]; V f4E0, f4F0; char pa[0x24]; unsigned char f524; char pb[0x37]; int f55C; };
struct Actor;
struct Battle;
extern "C" {
int rand(void);
void func_0882DF44(Cam *);
Actor *Actor_FindByKind(int);
float Actor_GetYaw(Actor *);
void func_0882D320(Cam *, int);
Battle *Battle_Get(void);
int func_0884E60C(Battle *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void func_0882FBE0(Cam *s, int mode, bool force)
{
    s->f3B8 = 0;
    if (mode == s->f320 && !force)
        return;
    s->f324 = s->f320;
    s->f320 = mode;
    s->f3D8 = 0;
    s->f48 |= 0x100;
    s->f48 &= ~0x200;
    if (!s->f524)
        func_0882DF44(s);
    else
    {
        V t;
        V *pt = &t;
        t.x = s->f340.x;
        t.y = s->f340.y;
        t.z = s->f340.z;
        s->f4E0 = t;
        pt->x = s->f330.x;
        pt->y = s->f330.y;
        t.z = s->f330.z;
        s->f4F0 = t;
    }
    s->f55C = 0;
    s->f48 |= 0x20;
    switch (s->f320)
    {
    case 0:
        break;
    case 13:
        s->f3D0 = 0;
    case 1:
        {
            Actor *a = Actor_FindByKind(s->f3BC);
            if (a)
                s->f384 = Actor_GetYaw(a) + 3.1415927f;
            s->f48 = 2;
            break;
        }
    case 15:
        s->f48 = 2;
        break;
    case 6:
    case 9:
        s->f3D0 = 0;
        break;
    case 2:
        if (s->f324 != 7)
        {
            func_0882D320(s, 0);
        }
        s->f440 = -1;
        s->f3F0 = 0;
        break;
    case 7:
    case 11:
    case 14:
        s->f410 = 0;
        if (s->f320 == 11)
        {
            int r = -1;
            Battle *b = Battle_Get();
            if (b)
                r = func_0884E60C(b);
            if (r != -1)
                s->f444 = r;
            else
            {
                Rng g;
                int v;
                do
                {
                    v = g.next() % 3;
                    if (v != s->f444)
                    {
                        s->f444 = v;
                        break;
                    }
                }
                while (1);
            }
        }
        break;
    }
}
