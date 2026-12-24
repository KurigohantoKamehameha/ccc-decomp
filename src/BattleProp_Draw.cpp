#include "game/battle_prop.h"

extern "C" {
typedef struct E {
    char d[0x240];
} E;

typedef struct P {
    E *arr;
    char pad[0x490];
    int n;
} P;

void Model_Draw(E *);

void BattleProp_Draw(BattleProp *prop)
{
    int i;
    if (((P *)prop->model) && prop->visible) {
        for (i = 0; i < ((P *)prop->model)->n; i++) {
            E *e = &((P *)prop->model)->arr[i];
            if (e)
                Model_Draw(e);
        }
        prop->updated = 0;
    }
}
}
