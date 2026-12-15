extern "C" {
struct Vertex { float u, v; unsigned int color; float x, y, z; };
struct GS { char pad[0x1C]; int f1C; };
extern GS g_GameState;
extern void *memset(void *, int, unsigned int);
extern void *Actor_FindByKind(int);
extern void func_088E790C(Vertex *, void *, void *, int, void *, int, float, float);
extern int func_0896182C(void);
extern void func_088C65FC(int, void *, void *, int, int, int, int, int, float, float, float);
void func_088C2004(char *o)
{
    char *a = (char *)Actor_FindByKind(0);
    if (a) {
        Vertex v[4];
        memset(v, 0, sizeof(v));
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = 0.0f;
        v[1].x = 480.0f;
        v[1].y = 0.0f;
        v[1].z = 0.0f;
        v[2].x = 0.0f;
        v[2].y = 272.0f;
        v[2].z = 0.0f;
        v[3].x = 480.0f;
        v[3].y = 272.0f;
        v[3].z = 0.0f;
        for (int i = 0; i < 4; i++) v[i].color = 0x64000000;
        func_088E790C(v, 0, 0, -1, 0, 12, 0.0f, 0.0f);
        func_088C65FC(func_0896182C(), o + 0x150, a + 0xA20, g_GameState.f1C, 999, 0xFF, 12, 0, 240.0f, 116.0f, 4.0f);
    }
}
}
