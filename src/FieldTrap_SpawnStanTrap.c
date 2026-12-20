typedef struct P { float x, y, z; int w; } P;
typedef struct V { float x, y, z, w; } V;
typedef struct O { char p[0x1B8]; void *owner; } O;
typedef struct X { char p[0x3C]; unsigned int flags; char q[0xA20 - 0x40]; P pos; } X;
extern char *g_FieldObjLists[4];
extern char D_08A211BC[];
int func_088DD940(int, const char *, int *, int *);
O *func_088E0174(char *, int, int, P *, V *, V *, int, int);
void FieldTrap_SpawnStanTrap(X *x)
{
    O *o;
    o = 0;
    if (!(x->flags & 0x8000)) {
        P pos = x->pos;
        V scale;
        V rot;
        int a, b;
        scale.x = 1.0f; scale.y = 1.0f; scale.z = 1.0f;
        rot.x = 0.0f; rot.y = 0.0f; rot.z = 0.0f;
        if (func_088DD940(-1, D_08A211BC, &a, &b))
            o = func_088E0174(g_FieldObjLists[1], a, b, &pos, &scale, &rot, 0, 0);
        if (o) o->owner = x;
    }
}
