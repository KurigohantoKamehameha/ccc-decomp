typedef struct S { int type; float r; } S;
typedef struct O { char p0[0x170]; float pos[4]; char p180[0x20]; S *s; } O;
int Sphere_Overlaps(float *, float *, float, float);
int FieldObj_IsTouching(O *a, O *b)
{
    S *s = a->s;
    S *t;
    if (s == 0) return 0;
    t = b->s;
    if (t == 0) return 0;
    switch (s->type) {
    case 0:
    case 1:
        break;
    case 2:
        if (Sphere_Overlaps(a->pos, b->pos, s->r, t->r)) return 1;
        break;
    case 3:
        break;
    }
    return 0;

}
