typedef struct It { char p[0x10]; int state; char q[0x1E0 - 0x14]; } It;
typedef struct L { char p[0x84]; int n; It *it; char q[0xD0 - 0x8C]; int w; } L;
typedef struct E { int a; int id; char p[0x14]; L *l; } E;
int DialogBox_GetTextLayer(void);
int DialogBox_GetFrameLayer();
void func_088E4AC0(L *, int, float, float);
#define MAX(a, b) ((a) < (b) ? (b) : (a))
int RenderTask_DrawDialogMob(void *o, E *e)
{
    L *l = e->l;
    int r = 1;
    int i; int w; int a, b;
    if (e->id == -1) return r;
    w = 0;
    a = DialogBox_GetTextLayer();
    b = DialogBox_GetFrameLayer();
    if (a > 0) w = MAX(w, a);
    if (b > 0) w = MAX(w, b);
    l->w = w;
    for (i = 0; i < l->n; i++) l->it[i].state = 8;
    func_088E4AC0(l, 0, 0.0f, 0.0f);
    return r;
}
