#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry { int id; int data[30]; } Entry;
typedef struct Table { int count; int pad[3]; } Table;
extern Table *D_08A2B608;
int Field_FindParam(int id, Entry *out) {
    Table *d020;
    int y40;
    Entry *e;
    if (!D_08A2B608) {
        return 0;
    }
    int i, n, r;
    d020 = D_08A2B608;
    r = 0;
    n = D_08A2B608->count;
    e = (Entry *)(1 + d020);
    for (i = 0; i < n; i++, e++) {
        if (e->id == id) {
            *out = *e;
            y40 = 1;
            r = y40;
            break;
        }
    }
    return r;
}
#ifdef __cplusplus
}
#endif
