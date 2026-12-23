#include "game/actor.h"

extern "C" {

typedef struct Model Model;

extern const char *D_08A2749C[1];
extern const char *D_08A274A0[2];
extern void Model_ShowShape(Model *, const char *, unsigned char);
int Actor_SelectAnkle(Actor *object, int selection)
{
    int kind = object->id;
    const char **names;
    int count;
    if (kind >= 0 && kind < 2) {
        names = D_08A2749C;
        count = 1;
    } else {
        names = D_08A274A0;
        count = 2;
    }
    if (!names || count < 0 || selection >= count)
        return 0;
    int i = 0;
    if (i < count) {
        const char **cursor = names;
        do {
            Model_ShowShape(((Model *)&object->resource.flags), names[i], 0);
            ++i;
            ++cursor;
        } while (i < count);
    }
    int shown = 1;
    Model_ShowShape(((Model *)&object->resource.flags), names[selection], 1);
    return shown;
}

}
