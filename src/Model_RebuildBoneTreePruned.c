struct Node { char pad0[0xA4]; void *child; char pad1[0xE0 - 0xA8]; short id; short fE2; void *sibling; };
struct Node *Model_GetBoneById(void *, int);
void Model_RebuildBone(void *, int);
struct Node *Model_GetBone(void *, void *);
void Model_RebuildBoneTreePruned(void *m, int id, int *arr, int count) {
    unsigned short skip, skip2;
    struct Node *c, *s;
    struct Node *n = Model_GetBoneById(m, id);
    if (!n) return;
    Model_RebuildBone(m, n->id);
    skip = 0;
    c = Model_GetBone(m, n->child);
    if (!c) skip = 1;
    if (arr && count && !skip) {
        int i;
        for (i = 0; i < count; i++) {
            if (arr[i] == c->id) { skip = 1; break; }
        }
    }
    if (!skip) Model_RebuildBoneTreePruned(m, c->id, arr, count);
    skip2 = 0;
    s = Model_GetBone(m, n->sibling);
    if (!s) skip2 = 1;
    if (arr && count && !skip2) {
        int i;
        for (i = 0; i < count; i++) {
            if (arr[i] == s->id) { skip2 = 1; break; }
        }
    }
    if (!skip2) Model_RebuildBoneTreePruned(m, s->id, arr, count);
}
