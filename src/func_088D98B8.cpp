extern "C" {
typedef struct O { char p[0x1C0]; void *list; } O;
extern int func_088D6718(void *, int);
extern int *func_088D6790(void *, int);
int *func_088D98B8(O *o, int id)
{
    int i;
    int *e;
    if (o->list && func_088D6718(o->list, 2) > 0) {
        for (i = 0; i < 10; i++) {
            e = func_088D6790(o->list, i);
            if (e && *e == id && *e >= 0) return e;
        }
    }
    return 0;
}

}
