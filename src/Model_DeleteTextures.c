#include "game/model.h"

typedef struct P { char p0[8]; int n; char pC[0x3C]; unsigned int flags; char p4C[4]; void **list; } P;

void TexBank_DeleteResource(void *);
void Model_FreeMemory(Model *, void **);
void Model_DeleteTextures(Model *s)
{
    int i;
    if (((P *)s->data) && ((P *)s->data)->list) {
        for (i = 0; i < ((P *)s->data)->n; i++) {
            void *e = ((P *)s->data)->list[i];
            if (e) {
                TexBank_DeleteResource(e);
                ((P *)s->data)->list[i] = 0;
            }
        }
        Model_FreeMemory(s, ((P *)s->data)->list);
        ((P *)s->data)->list = 0;
        ((P *)s->data)->flags &= ~4;
    }
}
