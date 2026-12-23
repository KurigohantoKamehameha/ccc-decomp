typedef struct {
    char data[24];
} Texture;

typedef struct {
    void *model;
    int f04;
    int count;
    Texture *textures;
    void *names;
    int f14;
    int character;
    int kind;
} TextureSet;

extern char D_089AFCA8[1], D_089AFCB8[1], D_089AFCC8[1], D_089AFCD8[1];
extern char D_089AFCE8[1], D_089AFCF4[1], D_089AFD00[1], D_089AFD0C[1];
extern char D_089AFD18[1], D_089AFD24[1];
extern int sprintf(char *, const char *, ...);
extern char *strstr(const char *, const char *);
extern const char *PackFile_GetName(void *, int);
extern void Model_SetMaterialTexture(void *, const char *, Texture *);

void Chara_SetDeathTextures(TextureSet *set, int index)
{
    char name[256];
    int part, i;
    if (!set) return;
    switch (set->kind) {
    case 2:
        for (part = 0; part < 4; ++part) {
            switch (part) {
            case 0: sprintf(name, D_089AFCA8, index + 1); break;
            case 1: sprintf(name, D_089AFCB8, index + 1); break;
            case 2: sprintf(name, D_089AFCC8, index + 1); break;
            case 3: sprintf(name, D_089AFCD8, index + 1); break;
            }
            for (i = 0; i < set->count; ++i) {
                if (strstr(PackFile_GetName(set->names, i), name)) {
                    switch (part) {
                    case 0: Model_SetMaterialTexture(set->model, D_089AFCE8, &set->textures[i]); break;
                    case 1: Model_SetMaterialTexture(set->model, D_089AFCF4, &set->textures[i]); break;
                    case 2: Model_SetMaterialTexture(set->model, D_089AFD00, &set->textures[i]); break;
                    case 3: Model_SetMaterialTexture(set->model, D_089AFD0C, &set->textures[i]); break;
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        sprintf(name, D_089AFD18, index + 1);
        for (i = 0; i < set->count; ++i) {
            if (strstr(PackFile_GetName(set->names, i), name)) {
                Model_SetMaterialTexture(set->model, D_089AFD24, &set->textures[i]);
                break;
            }
        }
        break;
    }
}
