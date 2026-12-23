extern "C" {
struct Bone { char pad00[0xA4]; int child; char padA8[0x38]; short id; short padE2; int next; };
Bone *Model_GetBoneById(void *, int);
Bone *Model_GetBone(void *, int);
void Model_RebuildBone(void *, int);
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
        Model_RebuildBoneTreeSkipping(m, id, list, n, 0); \
    else \
        Model_RebuildBoneTreeSkipping(m, id, list, n, 1);
void Model_RebuildBoneTreeSkipping(void *m, int root, int *list, int n, unsigned char skip) {
    Bone *b = Model_GetBoneById(m, root);
    if (b) {
        int id;
        int i, j;
        bool found = false;
        if (!skip) {
            Model_RebuildBone(m, b->id);
            Bone *c = Model_GetBone(m, b->child);
            if (c) {
                VISIT(c, i)
            }
        }
        found = false;
        b = Model_GetBone(m, b->next);
        if (b) {
            VISIT(b, j)
        }
        found = false;
    }
}
}
