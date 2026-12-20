typedef struct __attribute__((aligned(16))) { float x, y; } Point;
typedef struct {
    Point position;
    char pad10[16];
    unsigned int color;
    int mode, flags;
    char pad2C[12];
    int active;
    char pad3C[20];
} Surface;

typedef struct {
    char pad[0x44];
    void *table;
    char gap[8];
    Surface surface;
    int fA0, fA4, fA8, fAC, fB0, fB4, fB8, index;
} Logo;

extern void *D_08A29A48;
extern char D_08A2C798[1];
extern int D_089B7628[1];
void List_Init(void *, int);
void Surface_Ctor(Surface *);
void Surface_SetResource(Surface *, int);
void List_PushBack(void *, void *);
void func_0890F160(void *, int);

Logo *Logo_Update(Logo *logo)
{
    List_Init(logo, 0);
    logo->table = D_08A2C798;
    Surface *surface = &logo->surface;
    Surface_Ctor(surface);
    logo->fA0 = 0;
    logo->fB4 = 0;
    logo->fB8 = 0;
    logo->fA8 = 0;
    logo->fAC = 0;
    logo->fB0 = 0;
    logo->fA4 = 0;
    logo->index = 0;
    Point origin;
    origin.x = origin.y = 0.0f;
    surface->position = origin;
    Surface_SetResource(surface, D_089B7628[logo->index]);
    logo->surface.color = 0xFFFFFFFFu;
    logo->surface.color &= 0xFFFFFF;
    logo->surface.mode = 1;
    logo->surface.flags = 0;
    logo->surface.active = 1;
    List_PushBack(D_08A29A48, logo);
    func_0890F160(logo, 7);
    return logo;
}
