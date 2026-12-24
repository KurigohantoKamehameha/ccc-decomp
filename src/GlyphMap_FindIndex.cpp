struct Font;
struct E {
    short id;
    short a, b;
};

struct T {
    int n;
    E e[1];
};

extern "C" T *GlyphMap_GetTable(void *);

extern "C" int GlyphMap_FindIndex(Font *a, short id)
{
    T *t = GlyphMap_GetTable(a);
    if (t) {
        int n = t->n;
        E *e = t->e;
        int i;
        for (i = 0; i < n; i++) {
            if (e[i].id == id)
                return i;
        }
    }
    return -1;
}
