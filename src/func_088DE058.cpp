struct __attribute__((aligned(16))) Mat { float m[4][4]; };
struct U3 { float x, y, z; };
struct __attribute__((aligned(16))) V { float x, y, z; };
struct T { char p[0x108]; U3 pos, rot; };
struct A { char p[0x1C]; int f1C; char q[0x3F0 - 0x20]; char f3F0[0x934 - 0x3F0]; A *f934; };
extern "C" T *func_089566C4(int, int); extern "C" void func_088FCF98(void *, int, Mat *); extern "C" float func_08809580(A *); extern "C" void func_0882DED4(int, int, int, float, float, float, float, float, float); extern "C" void Sound_PlaySeIndex(void *, int, bool, int, int, int);
extern "C" int D_08A27468; extern "C" void *g_Sound;
static inline void Se(int id, bool ch){ Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void func_088DE058(A *a){ T *t = func_089566C4(0x1007000, 1); if (t) { Mat m; U3 v; func_088FCF98(a->f3F0, 0, &m); v.x = m.m[3][0]; v.y = m.m[3][1]; v.z = m.m[3][2]; v.y += 0.75f; t->pos = v; v.x = 0.0f; v.y = (a->f1C & 0x4000) ? func_08809580(a->f934) : func_08809580(a); v.z = 0.0f; t->rot = v; }
 func_0882DED4(D_08A27468, 4, 0x1E, 0.0f, 0.25f, 0.75f, 0.75f, 140.0f, 140.0f); Se(0x5E, false); }
