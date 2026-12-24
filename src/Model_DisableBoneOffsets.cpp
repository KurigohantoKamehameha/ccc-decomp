#include "game/model_data.h"
#include "game/model.h"
#include "game/model_funcs.h"

struct Skel {
    int n;
    ModelBone *b;
    int n8;
    int pad[1];
    int f10;
};

struct E16 {
    int a, b, c;
    unsigned char bC;
    char pad[3];
};

struct E24 {
    int w[6];
};

struct E64 {
    int w[16];
};

void Model_DisableBoneOffsets(Model *o)
{
    o->useBoneOffsets = 0;
}
