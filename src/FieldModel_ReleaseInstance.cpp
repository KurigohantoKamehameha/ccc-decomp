extern "C" {
struct E {
    char p[0x230];
    unsigned char used;
    char q[0x240 - 0x231];
};

struct O {
    struct E *models;
    char p[0x494 - 4];
    int modelCount;
};

void Model_FreeBoneTweens(struct E *);
void Model_FreeMaterialTweens(struct E *);

void FieldModel_ReleaseInstance(struct O *o, struct E *p)
{
    int i;
    for (i = 0; i < o->modelCount; i++) {
        if (&o->models[i] != p)
            continue;
        o->models[i].used = 0;
        Model_FreeBoneTweens(&o->models[i]);
        Model_FreeMaterialTweens(&o->models[i]);
        break;
    }
}
}
