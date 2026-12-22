struct V4 { float x, y, z, w; V4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}  };
struct __attribute__((aligned(16))) Mat { union { int m[16]; float f[16]; }; };
extern "C" int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
struct Actor { char p00[0x3F0]; int f3F0; char p3F4[0x7C]; void *f470; char p474[0x478]; int f8EC, f8F0, f8F4, f8F8, f8FC, f900; char p904[0x44]; int *f948; };
extern "C" {
extern float D_08A274A8, D_08A274AC;
int func_0880B17C(Actor *);
int func_0880B1D0(Actor *);
int func_088FCAD0(int *, int);
Mat *func_088FC894(int *, int);
void func_088FC8B4(int *, int, Mat *);
void sceVfpuMatrix4RotX(Mat *, Mat *, float);
}
inline int Pick() { Rng g; return g.next() % 5 + 5; }

extern "C" void func_0880D284(Actor *a)
{
    if (a->f470) {
        int closed = 0;
        if (a->f948[0] & 0x4000) {
            switch (a->f8F4) {
            case 0:
                switch (a->f8F8) {
                case 0:
                    closed = 0;
                    a->f8FC = func_0880B17C(a);
                    a->f8F8++;
                    break;
                case 3:
                    closed = 0;
                    int n = Pick();
                    a->f8F8 = 1;
                    a->f8FC = n;
                    break;
                case 1:
                    closed = 0;
                    if (--a->f8FC <= 0) {
                        a->f8FC = 2;
                        a->f8F8++;
                    }
                    break;
                case 2:
                    closed = 1;
                    if (--a->f8FC <= 0) {
                        if (func_0880B1D0(a)) {
                            a->f8F8 = 3;
                            a->f8F0 = 1;
                        } else {
                            a->f8F0 = 0;
                            a->f8F8 = 0;
                        }
                    }
                    break;
                }
                break;
            case 1:
                closed = 1;
                break;
            case 2:
                closed = 0;
                break;
            case 3:
                closed = 1;
                break;
            }
            int bone = func_088FCAD0(&a->f3F0, 0x320);
            if (bone < 0)
                return;
            Mat *src = func_088FC894(&a->f3F0, bone);
            if (!src)
                return;
            if (closed == 1) {
                if (a->f3F0 & 0x20000) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, D_08A274A8);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    func_088FC8B4(&a->f3F0, bone, &m);
                    a->f900 = 1;
                } else if (!a->f900) {
                    Mat m = *src;
                    V4 pos(m.f[12], m.f[13], m.f[14], m.f[15]);
                    m.f[12] = m.f[13] = m.f[14] = m.f[15] = 0.0f;
                    sceVfpuMatrix4RotX(&m, &m, D_08A274AC);
                    m.f[12] = pos.x;
                    m.f[13] = pos.y;
                    m.f[14] = pos.z;
                    m.f[15] = pos.w;
                    func_088FC8B4(&a->f3F0, bone, &m);
                    a->f900 = 1;
                }
            } else
                a->f900 = 0;
            a->f8EC = closed;
        }
    }
}
