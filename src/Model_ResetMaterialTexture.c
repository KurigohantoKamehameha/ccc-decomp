struct E { char name[0x20]; void *tex; char pad24[0x30 - 0x24]; };
struct K { char p[0x2C]; int f2C; char q[0x3C - 0x30]; };
struct T { int a, b; int n; struct E *e; int nk; struct K *k; char pad18[0x48 - 0x18]; unsigned int flags; int f4C; void **alt; };
struct F4 { int a; unsigned int f4; char p[8]; };
struct O { int a; struct T *f4; char p[0x140 - 8]; char *f140; char q[0x210 - 0x144]; struct F4 *f210; };
char *strstr(const char *, const char *); void TexRef_SetTexture(void *, void *);
void Model_ResetMaterialTexture(struct O *o, char *s)
{
    int i, j;
    if (o->f4) {
        for (i = 0; i < o->f4->n; i++) {
            if (strstr(o->f4->e[i].name, s) && o->f4->e[i].tex) {
                if ((o->f4->flags & 4) == 0) {
                    TexRef_SetTexture(o->f140 + i * 0x18, o->f4->e[i].tex);
                } else {
                    void *p = o->f4->alt[i];
                    if (p)
                        TexRef_SetTexture(o->f140 + i * 0x18, p);
                    else
                        TexRef_SetTexture(o->f140 + i * 0x18, o->f4->e[i].tex);
                }
                for (j = 0; j < o->f4->nk; j++) {
                    if (o->f4->k[j].f2C == i)
                        o->f210[j].f4 |= 4;
                }
            }
        }
    }
}
