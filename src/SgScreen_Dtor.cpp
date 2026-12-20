extern "C" {
struct ResourceName {
    const char *name;
    int id;
};

extern const ResourceName D_089B9460[8];
extern const ResourceName D_089B92E0[4];
extern const char *D_08A28EB4;
void SgAsset_Release(void *);
void TexBank_Free(int);
void Pak_Release(const char *);
void Mem_Free(void *);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
unsigned int strlen(const char *);

static inline void ReleasePak(const char *name)
{
    char path[256];
    memset(path, 0, sizeof(path));
    unsigned int length = strlen(name);
    memcpy(path, name, length);
    char *end = path + length;
    const char *extension = D_08A28EB4;
    memcpy(end, extension, strlen(extension));
    Pak_Release(path);
}

void SgScreen_Dtor(void *screen, int flags)
{
    if (!screen) return;
    SgAsset_Release(screen);
    for (int i = 11; i >= 0; --i) {
        TexBank_Free(0x259 + i);
    }
    for (int i = 7; i >= 0; --i) {
        ReleasePak(D_089B9460[i].name);
    }
    for (int i = 3; i >= 0; --i) {
        ReleasePak(D_089B92E0[i].name);
    }
    if (flags & 1) Mem_Free(screen);
}
}
