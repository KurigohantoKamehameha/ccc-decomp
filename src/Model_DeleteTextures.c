typedef struct P { char p0[8]; int n; char pC[0x3C]; unsigned int flags; char p4C[4]; void **list; } P;
typedef struct S { int f0; P *p; } S;
void TexBank_DeleteResource(void *);
void Model_FreeMemory(S *, void **);
void Model_DeleteTextures(S *s)
{
    int i;
    if (s->p && s->p->list) {
        for (i = 0; i < s->p->n; i++) {
            void *e = s->p->list[i];
            if (e) {
                TexBank_DeleteResource(e);
                s->p->list[i] = 0;
            }
        }
        Model_FreeMemory(s, s->p->list);
        s->p->list = 0;
        s->p->flags &= ~4;
    }
}
