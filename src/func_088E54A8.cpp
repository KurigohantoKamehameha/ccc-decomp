#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    int f0;
    int f4;
} Sub8E5;
typedef struct {
    int f0;
    int f4;
    int f8;
    Sub8E5 *fC;
} Item8E5;
typedef struct {
    int id;
    Item8E5 *item;
} Entry8E5;
typedef struct {
    int f0;
    int f4;
    int f8;
    Entry8E5 *fC;
} Obj8E5;
int File_Load(const char *, int, int, int, int, int);
int func_088F00D8(Obj8E5 *);
void *Mem_NewArray(int);
void *memset(void *, int, int);
int *func_088F0118(Obj8E5 *);
Item8E5 *func_088F0138(Obj8E5 *, int);
Sub8E5 *func_088E5428(Item8E5 *);
int func_088E5434(Item8E5 *, int);
const char *func_088F0230(Obj8E5 *, int);
int atoi(const char *);
int func_088E54A8(const char *path, Obj8E5 *o, int a2) {
    int i;
    Entry8E5 *x;
    int *flags;
    o->f0 = File_Load(path, 0, 0, -1, 0, 0);
    if (!o->f0) return 0;
    o->f8 = func_088F00D8(o);
    x = (Entry8E5 *)Mem_NewArray(o->f8 * 8);
    memset(x, 0, o->f8 * 8);
    flags = func_088F0118(o);
    for (i = 0; i < o->f8; i++) {
        if (flags[i]) {
            int j, id;
            const char *s;
            x[i].item = func_088F0138(o, i);
            x[i].item->fC = func_088E5428(x[i].item);
            for (j = 0; j < x[i].item->f4; j++) {
                x[i].item->fC[j].f4 = func_088E5434(x[i].item, j);
            }
            id = i;
            s = func_088F0230(o, i);
            if (s) id = atoi(s);
            x[i].id = id;
        } else {
            x[i].item = 0;
        }
    }
    o->f4 = a2;
    o->fC = x;
    return 1;
}
#ifdef __cplusplus
}
#endif
