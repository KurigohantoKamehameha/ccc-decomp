struct Script { char p[0x44]; int f44; char p48[0x8C]; void *fD4; char pD8[8]; };
extern "C" { void Script_Init(Script *); }
struct Actor;
struct Node { Actor *a; Node *next; int f8; };
struct Group { char p[0x910]; Node head; Node tail; char q[0x12E8]; };
struct GS { int f0, f4; char p8[0x14]; int f1C; };
struct SaveD { char p[0x10]; int f10, f14, f18; short f1C, f1E, f20, f22; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct Mat { V4 x, y, z, w; };
struct Data { char p[0x10]; int f10; char p14[0x260]; int f274; };
struct Info { int f0, f4; float f8, fC; char p10[8]; int f18; char p1C[8]; int f24; };
struct Shp { int f0; };
struct Eq { int f0, f4, f8, fC, f10; float f14; };
struct Slot { char p[0x420]; };
struct Model { char p[0x10]; float f10, f14, f18; };
struct ScriptS;
struct Actor { char p[0xC]; int kind, f10, id, side, f1C, f20, f24; char p28[0x4C]; int f74, f78; char p7C[0x84]; char f100[0xC]; int f10C; char p110[0x34]; int *f144; char p148[0x30]; int f178; Script *f17C; char p180[0x60]; Mat f1E0; char p220[0x1D0]; Model model; char p40C[0x1D4]; void *f5E0; char p5E4[0x2DC]; char f8C0[0x10]; char f8D0[0xC]; Shp *f8DC; int f8E0, f8E4, f8E8; char p8EC[0x20]; int f90C; Node f910, f91C; void *f928; int f92C, f930, f934; int f938, f93C, f940, f944; Info *info; int f94C, f950, f954; char p958[0x18]; float f970, f974, f978; char p97C[0x14]; char f990[0x10]; int f9A0; char f9A4[0x20]; char f9C4[0x24]; char f9E8[0x1C]; int fA04; char pA08[0x88]; float fA90; char pA94[8]; int fA9C, fAA0; char pAA4[0x3C]; Slot fAE0[4]; char p1B60[0x2C]; int f1B8C, f1B90; char p1B94[0x10]; int f1BA4; char p1BA8[0x3A]; unsigned char f1BE2; char p1BE3[0x2D]; };
extern "C" {
extern Group g_ActorMgr[4]; extern GS g_GameState; extern SaveD g_Save; extern char D_08B64458[1][5]; extern char *D_08A2B958; extern char D_08B64980[1], D_08B64BB0[1];
extern const char D_089AEF64[1];
extern const char D_089AEF78[1];
extern const char D_089AF158[1];
extern const char D_089AF178[1];
extern const char D_089AF194[1];
extern const char D_089AF1A8[1];
extern const char D_089AF1C0[1];
extern const char D_089AF1D4[1];
extern const char D_089AF1E4[1];
extern const char D_089AF1F8[1];
extern const char D_089AF208[1];
extern const char D_089AF21C[1];
extern const char D_089AF22C[1];
extern const char D_089AF23C[1];
extern const char D_089AF248[1];
extern const char D_089AF258[1];
extern const char D_089AF26C[1];
extern const char D_089AF27C[1];
extern const char D_089AF290[1];
extern const char D_089AF2A0[1];
extern const char D_089AF2B4[1];
extern const char D_089AF2C4[1];
extern const char D_089AF2D8[1];
extern const char D_089AF2E8[1];
extern const char D_089AF2FC[1];
Data *Chara_LoadData(int, int, int, int, int); void *func_088E1A24(int, int); void Actor_Ctor(Actor *); void *Mem_New(int); void DList_InsertAfter(Node *, Node *);
void func_0880BBC0(Actor *, float); void *memset(void *, int, unsigned); void *memcpy(void *, const void *, unsigned); int sprintf(char *, const char *, ...); void func_0881E900(Data *, void *, char *);
int func_088E1AAC(char *, int); Script *func_0898854C(void *, int, int, void (*)(Script *), int); Script *__vec_new(void *, int, int, void (*)(Script *)); int func_0896AF14(int);
void func_0881B88C(Actor *, int); void func_08829348(Actor *, int, int, int); void func_0881788C(Actor *); int func_08817568(Info *, int); void Chara_LoadModelFiles(Data *, int, int, int, unsigned char);
void func_0881E978(Data *, Model *, char *, int); void func_088FCFEC(Model *, float); void func_08809A18(Actor *, float); void func_088FDA80(Model *, int); Shp *func_088F8278(Model *, int, int);
void func_0881E9E8(Data *, int, int *, char *, int, int); void func_088F8384(Shp *, int, int); int func_08804000(int); int func_0896B21C(void); void func_088DD8A4(char *, int); void func_0881EA74(Data *, int *, char *, int);
void func_088F8398(Shp *, int); int Chara_LoadTextures(int, int, int, Model *, int); int Shadow_Create(Model *); void Vfpu_Mat4Identity(Mat *); void func_088FBCA8(Model *); void func_088237E8(Actor *); void func_0881FCBC(Actor *, Actor *);
int func_08821E40(int); void func_08808EB4(Actor *); int func_08815DF8(int); void func_08808E2C(Actor *, int); void Actor_SetHands(Actor *, int, int, int); void Model_ShowShape(Model *, const char *, int); void Actor_ShowWeapon(Actor *, int, int);
void Actor_ShowGlasses(Actor *, int); void func_0880AFA0(Actor *, int); void func_0880B0E8(Actor *, int); void func_088FCF98(Model *, int, Mat *); void Actor_ShowCheek(Actor *, int); void func_0880B878(Actor *, int); int func_0896B0EC(void); void func_088FDAA4(Model *, void *);
int func_088FD5D4(Model *, int); void func_088E3D94(Slot *, unsigned char, unsigned char, unsigned char, unsigned char, float); void func_088E3C04(Slot *, int); void func_0881F7B8(Actor *); char *Chara_GetSlot(int); int File_Load(const char *, int, int, int, int, int);
void func_0880F504(void *, int, int); void func_0880838C(void); void func_08813038(void *, Actor *, void (*)(void)); void func_088086B0(void *, char *); void func_0881E7E0(int, int, bool, int); void func_08808A6C(Actor *, int, int, int, int, short, short, short, short); void func_08808C70(Actor *, int, int);
}
inline void *operator new(unsigned n) { return Mem_New(n); }
inline void *operator new(unsigned n, int k) { return func_088E1A24(n, k); }
struct ActorC : Actor { ActorC() { Actor_Ctor(this); } };
inline Script *Scripts(int n) { Script *s = 0; int k = n; int off = func_088E1AAC(D_08A2B958 + 0x1C0, 1); if (off) s = func_0898854C((char *)(off + (int)D_08A2B958), k, 0xE0, Script_Init, 0); return s; }
extern "C" Actor *Chara_LoadModel(int side, int kind, int id, int slot, int arg4, bool player, int arg6, int arg7, int arg8, int num, int variant, bool quiet, bool force, bool alt, bool async)
{
    int mode = 0, flags = 0;
    GS *gs = &g_GameState;
    char path[0x40];
    char *pp = path;
    Eq *tab[4];
    const char *name = D_08B64458[id];
    if (alt)
    {
        flags = 2;
        mode = 0x1000;
    }
    Data *data = Chara_LoadData(id, mode, num, variant, async);
    Actor *a;
    if (async)
        a = new (1) ActorC;
    else
        a = new ActorC;
    if (a)
        a->f1BE2 = async;
    if (player)
    {
        DList_InsertAfter(&g_ActorMgr[side].head, &a->f910);
        DList_InsertAfter(&g_ActorMgr[side].tail, &a->f91C);
        a->f928 = &g_ActorMgr[side];
    }
    a->id = id;
    a->kind = kind;
    a->f10 = kind;
    a->side = side;
    a->f1C = 0;
    a->f20 = 0;
    a->f24 = slot;
    a->f20 |= flags;
    if (g_GameState.f4 & 0x40)
        func_0880BBC0(a, 23.0f);
    else
        func_0880BBC0(a, 16.0f);
    memset(a->f990, 0, 0x10);
    if (a->f20 & 2)
        sprintf(path, D_089AEF64, name);
    else
        sprintf(path, D_089AEF78, name);
    func_0881E900(data, a->f100, path);
    a->f178 = 2;
    if (async)
    {
        a->f17C = Scripts(a->f178);
    }
    else
        a->f17C = __vec_new(0, a->f178, 0xE0, Script_Init);
    for (int i = 0; i < a->f178; i++)
    {
        a->f17C[i].fD4 = a->f100;
        a->f17C[i].f44 = (int)a->f144;
    }
    a->f10C = 0;
    a->f938 = (int)a->f144 + a->f144[0];
    a->f93C = (int)a->f144 + a->f144[1];
    a->f940 = (int)a->f144 + a->f144[2];
    a->f944 = (int)a->f144 + a->f144[3];
    a->info = (Info *)((int)a->f144 + a->f144[4]);
    a->f94C = (int)a->f144 + a->f144[5];
    tab[0] = (Eq *)((int)a->f144 + a->f144[6]);
    tab[1] = (Eq *)((int)a->f144 + a->f144[7]);
    tab[2] = (Eq *)((int)a->f144 + a->f144[8]);
    tab[3] = (Eq *)((int)a->f144 + a->f144[9]);
    int st = func_0896AF14(g_GameState.f1C);
    { int *h = a->f144;
    if (!st) { a->f950 = (int)h + h[11]; h = a->f144; } else { a->f950 = (int)h + h[12]; h = a->f144; }
    int p = h[13]; a->f954 = (int)h + p; }
    a->f1BA4 = (int)a->f144 + a->f144[14];
    if (player)
    {
        func_0881B88C(a, a->f950);
        func_0881B88C(a, a->f954);
    }
    a->f74 = 0;
    a->f78 = -1;
    a->f930 = 0;
    a->f934 = 0;
    a->f1B90 = arg4;
    a->f1B8C = arg6;
    func_08829348(a, arg7, arg6, 0);
    if (player && kind != 0 && kind != 1)
        func_0881788C(a);
    Chara_LoadModelFiles(data, func_08817568(a->info, id), 0, player, async);
    if (data->f10 >= 0)
    {
        if (a->f20 & 2)
            sprintf(path, D_089AF158, name, variant, data->f10, 0);
        else
            sprintf(path, D_089AF178, name, variant, data->f10, 0);
    }
    else
        sprintf(path, D_089AF194, name, variant);
    func_0881E978(data, &a->model, path, async);
    a->fA9C = variant;
    if (player)
        func_088FCFEC(&a->model, a->info->f8);
    else
    {
        func_08809A18(a, a->info->fC);
        func_088FCFEC(&a->model, a->info->fC);
    }
    func_088FDA80(&a->model, 1);
    a->f8DC = func_088F8278(&a->model, 8, async);
    if (player)
        a->f8DC->f0 |= 4;
    if (data->f10 >= 0)
    {
        if (a->f20 & 2)
            sprintf(path, D_089AF1A8, name, data->f10);
        else
            sprintf(path, D_089AF1C0, name, data->f10);
    }
    else
        sprintf(path, D_089AF1D4, name);
    int out;
    func_0881E9E8(data, 0, &out, path, 0, async);
    func_088F8384(a->f8DC, 0, out);
    if (a->info->f24 == 0)
        func_088F8384(a->f8DC, 2, func_08804000(0));
    else
        if (a->info->f24 == 1)
            func_088F8384(a->f8DC, 2, func_08804000(1));
    bool second = false;
    if (force)
    {
        if (a->info->f0 & 0x80)
            second = true;
    }
    else
        if ((a->info->f0 & 0x80) && func_0896B21C())
            second = true;
    if (second)
    {
        if (data->f10 >= 0)
            sprintf(path, D_089AF1E4, name, data->f10);
        else
            sprintf(path, D_089AF1F8, name);
        func_0881E9E8(data, 4, &out, path, 0, async);
        func_088F8384(a->f8DC, 4, out);
    }
    a->fAA0 = num;
    if ((a->info->f0 & 2) && player && a->f10 + 10 < 32)
    {
        if (alt)
            sprintf(path, D_089AF208, name);
        else
            sprintf(path, D_089AF21C, name);
        func_088DD8A4(path, a->f10 + 10);
    }
    if (a->info->f0 & 4)
    {
        sprintf(path, D_089AF22C, name);
        func_0881EA74(data, &a->f8E4, path, 0);
        func_088F8398(a->f8DC, a->f8E4);
    }
    if (variant == 2 || variant == 3)
        a->f8E8 = Chara_LoadTextures(id, num, variant, &a->model, async);
    if (!(g_GameState.f4 & 0x40) || (g_GameState.f4 & 0x80))
        a->f90C = Shadow_Create(&a->model);
    a->model.f10 = 0.0f;
    a->model.f14 = 0.0f;
    a->model.f18 = 0.0f;
    Mat m;
    Vfpu_Mat4Identity(&m);
    memcpy(&a->f1E0, &m, 0x40);
    func_088FBCA8(&a->model);
    if (player)
    {
        func_088237E8(a);
        Node *h = &g_ActorMgr[side].head;
        Actor *b = h->next->a;
        a->f928 = b;
        a->f92C = 0;
        func_0881FCBC(a, b);
        if (!func_08821E40(id))
            func_08808EB4(a);
    }
    else
        if (!quiet)
        {
            if (func_08815DF8(id) == 1 && !func_08821E40(id))
                func_08808E2C(a, id);
        }
    if (a->info->f18)
    {
        Actor_SetHands(a, 0, 0, 0);
        Actor_SetHands(a, 1, 0, 0);
    }
    Model_ShowShape(&a->model, D_089AF23C, 0);
    Model_ShowShape(&a->model, D_089AF248, 0);
    Actor_ShowWeapon(a, 0, 0);
    Actor_ShowWeapon(a, 1, 0);
    Actor_ShowWeapon(a, 2, 0);
    Actor_ShowWeapon(a, 3, 0);
    Actor_ShowWeapon(a, 4, 0);
    Actor_ShowWeapon(a, 5, 0);
    Actor_ShowWeapon(a, 6, 0);
    switch (id)
    {
    case 0:
    case 1:
        Actor_ShowGlasses(a, 0);
        break;
    }
    if (player)
    {
        switch (id)
        {
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 27:
        case 28:
        case 29:
        case 30:
            Actor_SetHands(a, 0, 1, 0);
            Actor_SetHands(a, 1, 1, 0);
            break;
        }
    }
    func_0880AFA0(a, 0);
    a->f8E0 = data->f274;
    func_0880B0E8(a, 0);
    func_088FCF98(&a->model, 0x10, &m);
    a->fA90 = m.w.y;
    Actor_ShowCheek(a, 0);
    int scene = g_GameState.f1C;
    if (a->id == 15)
    {
        if (scene == 0x1F)
            func_0880B878(a, 1);
        else
            func_0880B878(a, 0);
    }
    else
        if (func_0896B0EC())
            func_0880B878(a, 1);
        else
            func_0880B878(a, 0);
    switch (a->info->f24)
    {
    case 0:
        func_088FDAA4(&a->model, D_08B64980);
        break;
    case 1:
        func_088FDAA4(&a->model, D_08B64BB0);
        break;
    }
    a->f970 = 0.0f;
    a->f974 = 1.0f;
    a->f978 = 0.0f;
    for (int i = 0; i < 4; i++)
    {
        if (tab[i]->f0 != -1)
        {
            int key = func_088FD5D4(&a->model, tab[i]->f0);
            if (key)
            {
                Eq *e = tab[i];
                func_088E3D94(a->fAE0 + i, e->f4, e->f8, e->fC, e->f10, e->f14);
                func_088E3C04(&a->fAE0[i], key);
                func_088FDA80(&a->model, 0x1000);
            }
        }
    }
    if (player)
        func_0881F7B8(a);
    if (a->info->f0 & 0x100)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->f10 >= 0)
            sprintf(buf, D_089AF258, Chara_GetSlot(id), data->f10);
        else
            sprintf(buf, D_089AF26C, Chara_GetSlot(id));
        int file = File_Load(buf, 0, 0, -1, 0, 0);
        if (file)
        {
            a->f9A0 = file;
            func_0880F504(a->f8D0, file, 0);
            func_08813038(a->f8C0, a, func_0880838C);
            a->f5E0 = a->f8C0;
        }
    }
    if (a->info->f0 & 0x200)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->f10 >= 0)
            sprintf(buf, D_089AF27C, Chara_GetSlot(id), data->f10);
        else
            sprintf(buf, D_089AF290, Chara_GetSlot(id));
        func_088086B0(a->f9A4, buf);
    }
    if (a->info->f0 & 0x400)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->f10 >= 0)
            sprintf(buf, D_089AF2A0, Chara_GetSlot(id), data->f10);
        else
            sprintf(buf, D_089AF2B4, Chara_GetSlot(id));
        func_088086B0(a->f9C4, buf);
    }
    if (a->info->f0 & 0x800)
    {
        char buf[0x80];
        memset(buf, 0, 0x80);
        if (data->f10 >= 0)
            sprintf(buf, D_089AF2C4, Chara_GetSlot(id), data->f10);
        else
            sprintf(buf, D_089AF2D8, Chara_GetSlot(id));
        func_088086B0(a->f9E8, buf);
        a->fA04 = 0;
    }
    else
        if (a->info->f0 & 0x1000)
        {
            char buf[0x80];
            memset(buf, 0, 0x80);
            if (data->f10 >= 0)
                sprintf(buf, D_089AF2E8, Chara_GetSlot(id), data->f10);
            else
                sprintf(buf, D_089AF2FC, Chara_GetSlot(id));
            func_088086B0(a->f9E8, buf);
            a->fA04 = 1;
        }
    if (player && (a->info->f0 & 0x2000))
        func_0881E7E0(a->id, a->fAA0, (a->f20 & 2) != 0, async);
    func_08808A6C(a, id, g_Save.f10, g_Save.f14, g_Save.f18, g_Save.f1C, g_Save.f1E, g_Save.f20, g_Save.f22);
    func_08808C70(a, id, num);
    return a;
}
