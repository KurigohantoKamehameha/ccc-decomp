extern "C" {
typedef struct Ref {
    int off;
    int pad[2];
} Ref;

typedef struct CamAnim {
    int pad[2];
    Ref a[3];
    Ref b[3];
    Ref c[3];
    Ref d;
    int e;
    int pad2;
    int flags;
} CamAnim;

void CamAnim_Relocate(CamAnim *r)
{
    int i;
    if (r == 0)
        return;
    if (r->flags & 1)
        return;
    for (i = 0; i < 3; i++) {
        r->a[i].off = r->a[i].off ? r->a[i].off + (int)&r->a[i].off : 0;
        r->b[i].off = r->b[i].off ? r->b[i].off + (int)&r->b[i].off : 0;
        r->c[i].off = r->c[i].off ? r->c[i].off + (int)&r->c[i].off : 0;
    }
    r->d.off = r->d.off ? r->d.off + (int)&r->d.off : 0;
    r->e = r->e ? r->e + (int)&r->e : 0;
    r->flags |= 1;
}
}
