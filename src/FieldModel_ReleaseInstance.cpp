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

void FieldModel_ReleaseInstance(void *o, void *p)
{
    int i;
    for (i = 0; i < ((O *)o)->modelCount; i++) {
        if (&((O *)o)->models[i] != (E *)p)
            continue;
        ((O *)o)->models[i].used = 0;
        Model_FreeBoneTweens(&((O *)o)->models[i]);
        Model_FreeMaterialTweens(&((O *)o)->models[i]);
        break;
    }
}
}
