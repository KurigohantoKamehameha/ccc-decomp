struct Node { char pad0[0xA4]; void *child; char pad1[0xE0 - 0xA8]; short id; short fE2; void *sibling; };
struct Node *func_088FCBC0(void *, int);
void func_088FE3E0(void *, int);
struct Node *func_088FCB7C(void *, void *);
void func_088FE274(void *m, int id, int *arr, int count) {
    unsigned short skip, skip2;
    struct Node *c, *s;
    struct Node *n = func_088FCBC0(m, id);
    if (!n) return;
    func_088FE3E0(m, n->id);
    skip = 0;
    c = func_088FCB7C(m, n->child);
    if (!c) skip = 1;
    if (arr && count && !skip) {
        int i;
        for (i = 0; i < count; i++) {
            if (arr[i] == c->id) { skip = 1; break; }
        }
    }
    if (!skip) func_088FE274(m, c->id, arr, count);
    skip2 = 0;
    s = func_088FCB7C(m, n->sibling);
    if (!s) skip2 = 1;
    if (arr && count && !skip2) {
        int i;
        for (i = 0; i < count; i++) {
            if (arr[i] == s->id) { skip2 = 1; break; }
        }
    }
    if (!skip2) func_088FE274(m, s->id, arr, count);
}
