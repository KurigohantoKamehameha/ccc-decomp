struct __attribute__((aligned(16))) Pos {
    float x;
    float y;
    Pos() { x = 0.0f; y = 0.0f; }
};
union Color {
    unsigned int v;
    struct { unsigned char r, g, b, a; } c;
};
struct EntryC {
    int f0;
    int f4;
    int f8;
};
struct Obj {
    char pad0[0x50];
    char f50[0x124 - 0x50];
    int f124;
    char pad1[0x1A0 - 0x128];
    char f1A0[0x20];
};
extern "C" {
extern struct Pos D_08B64F60;
extern const char D_089BD0A8[1];
extern const char *D_08A295A0[3];
extern struct EntryC D_089BCF78[3];
void *Chunk_Find(void *, int);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, struct Pos *);
union Color Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, struct Pos *, struct Pos *, void *, unsigned int, int, int);
void func_088CF800(struct Obj *, int, bool);
int func_088CFAFC(struct Obj *);
void func_088CF0BC(struct Obj *);
}
void func_088CF0BC(struct Obj *s) {
    int i;
    int *p124 = &s->f124;
    for (i = 0; i < 3; i++) {
        void *txt = Chunk_Find(s->f1A0, i + 0x50);
        if (txt) {
            Pos pos;
            union Color col;
            Layout_GetPartPos(s->f50, Layout_FindPart(s->f50, D_08A295A0[i]), &pos);
            pos.y += D_08B64F60.y * 0.5f;
            col = Layout_GetPartColorNamed(s->f50, D_08A295A0[i]);
            if (*p124 == i) {
                col.c.r = 0xD;
                col.c.g = 0x30;
                col.c.b = 0x48;
                void *txt2 = Chunk_Find(s->f1A0, i + 0x438);
                if (txt2) {
                    Pos pos2;
                    union Color col2;
                    Layout_GetPartPos(s->f50, Layout_FindPart(s->f50, D_089BD0A8), &pos2);
                    pos2.y += D_08B64F60.y * 0.5f;
                    col2 = Layout_GetPartColorNamed(s->f50, D_089BD0A8);
                    Layout_DrawText(s->f50, &pos2, &D_08B64F60, txt2, col2.v, 0x10, 3);
                }
                func_088CF800(s, D_089BCF78[i].f0, false);
            }
            if (!func_088CFAFC(s) && i == 2) {
                col.c.r = 0x96;
                col.c.g = 0x96;
                col.c.b = 0x96;
            }
            Layout_DrawText(s->f50, &pos, &D_08B64F60, txt, col.v, 0x10, 3);
        }
    }
}
