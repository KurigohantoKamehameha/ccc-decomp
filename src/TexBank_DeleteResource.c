typedef struct A { char pad[0x10]; void *p; char pad1[0xC]; } A;
typedef struct B { char pad[0xC]; void *p; } B;
typedef struct O { int na; int nb; A *a; B *b; } O;
void Edram_Delete(void *);
void TexBank_DeleteResource(O *o)
{
    int i;
    if (o == 0) return;
    if (o->a) {
        for (i = 0; i < o->na; i++) {
            if (o->a[i].p) {
                Edram_Delete(o->a[i].p);
                o->a[i].p = 0;
            }
        }
        Edram_Delete(o->a);
        o->a = 0;
    }
    if (o->b) {
        for (i = 0; i < o->nb; i++) {
            if (o->b[i].p) {
                Edram_Delete(o->b[i].p);
                o->b[i].p = 0;
            }
        }
        Edram_Delete(o->b);
        o->b = 0;
    }
    Edram_Delete(o);
}
