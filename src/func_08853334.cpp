extern "C" {
struct Row { int a[4]; int b[4]; };
struct Battle { char pad0[0x44]; void* f44; unsigned char f48; char pad49[0x3]; int f4C; int f50; int f54; int f58[4]; int f68[4]; int f78[4]; int f88[4]; int f98[4]; int fA8[4]; int fB8; int fBC; int fC0; int fC4; int fC8; int fCC[4]; int fDC; int fE0; int fE4; int fE8; char padEC[0x4]; int fF0; char padF4[0x10]; char f104[0x218]; int f31C; int f320; char pad324[0x4]; int f328; int f32C; char pad330[0x10]; int f340; int f344; int f348; int f34C; int f350; int f354; unsigned char f358; unsigned char f359; char pad35A[0x2]; int f35C; int f360; int f364; int f368; int f36C; int f370; int f374; int f378; int f37C; int f380; int f384; char pad388[0x24]; int f3AC; int f3B0; int f3B4; int f3B8; int f3BC; int f3C0; int f3C4; unsigned char f3C8; char pad3C9[0x3]; int f3CC; int f3D0; char pad3D4[0xC]; int f3E0; char pad3E4[0x3C]; unsigned char f420; char pad421[0x3]; int f424; int f428; int f42C; int f430; unsigned char f434; char pad435[0x3]; int f438; unsigned char f43C; char pad43D[0x3]; int f440; int f444; int f448; float f44C; float f450; char pad454[0x8]; };
extern Row D_08A28498[1];
extern void *D_08A2C528[1];
void List_Init(Battle *, void *);
void *func_08850520(void *);
void __vec_new(void *, int, int, void *(*)(void *));
void func_0884E7F0(Battle *, int);
int func_08823E1C(int);
Battle *func_08853334(Battle *s, int arg)
{
    List_Init(s, 0);
    s->f44 = D_08A2C528;
    s->f48 = 1;
    s->f4C = 0; s->fC0 = 0; s->fC4 = 0; s->fC8 = 0;
    s->f50 = -1;
    s->f54 = 0;
    for (int i = 0; i < 4; i++) {
        s->f58[i] = -1; s->f68[i] = -1; s->fCC[i] = 0; s->f88[i] = -1; s->f98[i] = 1; s->fA8[i] = -1; s->f78[i] = 0;
    }
    s->fB8 = 0x82;
    s->fBC = 0; s->fDC = 0; s->fE0 = 0; s->fE4 = 0; s->fE8 = 0; s->fF0 = 0;
    __vec_new(s->f104, 2, 0x10C, func_08850520);
    s->f31C = -1; s->f320 = -1; s->f328 = 0; s->f32C = 0; s->f340 = 0; s->f344 = 0; s->f348 = 0; s->f34C = 0; s->f350 = 0; s->f354 = 0;
    s->f358 = 0; s->f359 = 1; s->f35C = 0; s->f360 = 0; s->f364 = -1; s->f368 = -1; s->f36C = 0; s->f370 = 0; s->f374 = -1; s->f378 = 0; s->f37C = 0; s->f380 = -1; s->f384 = 0;
    s->f3C0 = 0; s->f3B4 = 0; s->f3B0 = 0; s->f3AC = 0; s->f3BC = -1; s->f3B8 = -1; s->f3C4 = 0; s->f3C8 = 0; s->f3CC = 0; s->f3D0 = 0; s->f3E0 = 0;
    s->f420 = 0; s->f424 = 0; s->f428 = 0; s->f42C = 0; s->f430 = 0; s->f434 = 0; s->f438 = 0; s->f43C = 0; s->f440 = 0; s->f444 = 0; s->f448 = 0;
    s->f44C = 0.0f; s->f450 = 0.0f;
    func_0884E7F0(s, arg);
    s->fE4 = 1;
    bool set;
    if (s->f50 == -1) {
        set = 0;
        for (int j = 0; j < 4; j++) {
            if (j == 0) {
                if (s->f58[j] == 0x14) {
                    switch (s->fA8[j]) { case 2: s->f78[j] = 1; break; case 4: s->f78[j] = 2; break; case 3: s->f78[j] = 3; break; }
                } else {
                    switch (s->fA8[j]) { case 1: s->f78[j] = 1; break; case 2: s->f78[j] = 2; break; case 3: s->f78[j] = 4; break; case 4: s->f78[j] = 3; break; }
                }
            }
            int v = -1; if (s->f68[j] != -1) v = func_08823E1C(s->f68[j] + s->f78[j]); s->f58[j] = v;
        }
    } else set = 1;
    if (set) {
        for (int k = 0; k < 4; k++) {
            int id = D_08A28498[s->f50].a[k];
            s->f68[k] = id;
            if (id != -1) {
                s->f58[k] = func_08823E1C(id);
                s->f88[k] = D_08A28498[s->f50].b[k];
            }
        }
    }
    return s;
}
}
