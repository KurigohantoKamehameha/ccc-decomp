#include "game/battle_prop.h"

typedef struct E { char d[0x240]; } E;
typedef struct P { E *arr; char pad[0x490]; int n; } P;

void Model_Draw(E *);
void BattleProp_Draw(BattleProp *s)
{
    int i;
    if (((P *)s->model) && s->visible) {
        for (i = 0; i < ((P *)s->model)->n; i++) {
            E *e = &((P *)s->model)->arr[i];
            if (e)
                Model_Draw(e);
        }
        s->updated = 0;
    }
}
