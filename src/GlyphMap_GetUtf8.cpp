extern "C" {
typedef struct Ent {
    short id;
    signed char s[4];
} Ent;

typedef struct Tbl {
    int n;
    Ent e[1];
} Tbl;

Tbl *GlyphMap_GetTable(int);
void sceVfpuMemcpy(void *, const void *, int);

void GlyphMap_GetUtf8(int a, short id, char *out, int *len)
{
    Tbl *t = GlyphMap_GetTable(a);
    int n = 0;
    if (t) {
        Ent *e = t->e;
        short i;
        for (i = 0; i < t->n; i++) {
            if (e[i].id == id) {
                signed char c = e[i].s[0];
                if (((c & 0xF0) ^ 0xF0) == 0)
                    n = 4;
                else if (((c & 0xE0) ^ 0xE0) == 0)
                    n = 3;
                else if (((c & 0xC0) ^ 0xC0) == 0)
                    n = 2;
                else if ((unsigned char)c < 0x80)
                    n = 1;
                if (n > 0 && out)
                    sceVfpuMemcpy(out, e[i].s, n);
                break;
            }
        }
    }
    if (len)
        *len = n;
}
}
