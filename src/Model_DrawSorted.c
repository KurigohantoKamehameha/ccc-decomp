typedef struct Obj { unsigned int flags; char pad4[0x3C]; float mtx[16]; char pad80[0x144 - 0x80]; unsigned char alpha; char pad145[0x208 - 0x145]; int dl; char pad20C[0x21C - 0x20C]; float fogNear; float fogFar; int fogColor; } Obj;
typedef struct StateCmd { int op; int state; unsigned char on; } StateCmd;
typedef struct FogCmd { int op; int color; float fogNear; float fogFar; } FogCmd;
typedef struct CallCmd { int op; int list; } CallCmd;
extern int *g_RenderQueue;
int ModelClip_Draw(Obj *);
void Model_UpdateDrawLists(Obj *);
void Model_QueueDraw(Obj *);
void RenderQueue_Select(int);
void sceVfpuMemcpy(void *, const void *, int);
void sceGuSetMatrix(int, const void *);
void func_08996744(int);
void sceGuCallList(int);
static inline void PutFog(float n, float f, int color)
{
    FogCmd *k = (FogCmd *)*g_RenderQueue;
    k->op = 4;
    k->color = color;
    k->fogNear = n;
    k->fogFar = f;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}
static inline void PutState(int state, unsigned char on)
{
    StateCmd *k = (StateCmd *)*g_RenderQueue;
    k->op = 0xA;
    k->state = state;
    k->on = on;
    *g_RenderQueue += 0xC;
    *(int *)*g_RenderQueue = 0;
}
static inline void PutCall(int list)
{
    CallCmd *k = (CallCmd *)*g_RenderQueue;
    k->op = 0x1E;
    k->list = list;
    *g_RenderQueue += 8;
    *(int *)*g_RenderQueue = 0;
}
void Model_DrawSorted(Obj *o)
{
    int *c;
    if (!(o->flags & 0x8000) || !ModelClip_Draw(o)) {
        if (!(o->flags & 0x100))
            Model_UpdateDrawLists(o);
        if (!(o->flags & 0x18)) {
            Model_QueueDraw(o);
        } else if (o->alpha != 0xFF) {
            RenderQueue_Select(1);
            if (o->flags & 0x10000) {
                PutState(7, 1);
                PutFog(o->fogNear, o->fogFar, o->fogColor);
            }
            c = (int *)*g_RenderQueue;
            c[0] = 0x12;
            sceVfpuMemcpy(c + 4, o->mtx, 0x40);
            *g_RenderQueue += 0x50;
            *(int *)*g_RenderQueue = 0;
            PutCall(o->dl);
            c = (int *)*g_RenderQueue;
            c[0] = 0x13;
            *g_RenderQueue += 4;
            *(int *)*g_RenderQueue = 0;
        } else {
            sceGuSetMatrix(2, o->mtx);
            func_08996744(0);
            sceGuCallList(o->dl);
        }
    }
}
