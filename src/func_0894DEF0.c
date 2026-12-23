#include "game/vec.h"

typedef struct D { int f0; Vec3 pos; char p10[0x30]; unsigned char n; char p41[3]; char list[0x320]; char tbl[0x2C]; float sx, sy; char p398[4]; char flags; } D;
typedef struct O { char p[0x4C]; Vec3 pos; } O;
extern D D_08AF08FC;
void *sceVfpuMemcpy(void *, const void *, int);
void *sceVfpuMemset(void *, int, int);
Vec3 *func_08940A28(Vec3 *, Vec3 *);
int func_0894DD28(void *, int, O *, Vec3 *, Vec3 *);
void func_0894EF4C(void *, void *, int, void *, O *);
void func_0894DEF0(O *o)
{
    D *d = &D_08AF08FC;
    Vec3 s = { 0.0f, 0.0f, 0.0f };
    Vec3 t;
    char buf[0x78];
    float x, y;
    sceVfpuMemcpy(&d->pos, &o->pos, sizeof(Vec3));
    func_08940A28(&s, &d->pos);
    x = s.x;
    y = s.y;
    d->sx = x;
    d->sy = y;
    d->flags &= ~1;
    if (x < 0.0f || !(x <= 480.0f) || y < 0.0f || !(y <= 272.0f)) return;
    sceVfpuMemset(buf, 0, sizeof(buf));
    d->n = func_0894DD28(buf, 10, o, &s, &t);
    func_0894EF4C(d->list, d->tbl, d->n, buf, o);
    d->flags |= 1;
}
