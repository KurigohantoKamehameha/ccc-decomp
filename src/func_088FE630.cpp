extern "C" {
struct Bone { char pad00[0xA4]; int child; char padA8[0x38]; short id; short padE2; int next; };
Bone *func_088FCBC0(void *, int);
Bone *func_088FCB7C(void *, int);
void func_088FE3E0(void *, int);
#define VISIT(BONE, I) \
    id = BONE->id; \
    if (list && n) { \
        for (I = 0; I < n; I++) { \
            if (list[I] == id) { \
                found = true; \
                break; \
            } \
        } \
    } \
    if (!found) \
        func_088FE630(m, id, list, n, 0); \
    else \
        func_088FE630(m, id, list, n, 1);
void func_088FE630(void *m, int root, int *list, int n, unsigned char skip) {
    Bone *b = func_088FCBC0(m, root);
    if (b) {
        int id;
        int i, j;
        bool found = false;
        if (!skip) {
            func_088FE3E0(m, b->id);
            Bone *c = func_088FCB7C(m, b->child);
            if (c) {
                VISIT(c, i)
            }
        }
        found = false;
        b = func_088FCB7C(m, b->next);
        if (b) {
            VISIT(b, j)
        }
        found = false;
    }
}
}
