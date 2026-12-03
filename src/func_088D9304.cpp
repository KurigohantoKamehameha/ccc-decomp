extern "C" {
typedef struct E { int f0; int id; } E;
typedef struct O { char p[0x1C0]; void *list; } O;
extern int func_088D6718(void *, int);
extern E *func_088D6820(void *, int);
int func_088D9304(O *o, int id)
{
    int r = 0;
    int i;
    if (func_088D6718(o->list, 4) > 0) {
        for (i = 0; i < 15; i++) {
            if (func_088D6820(o->list, i)->id == id) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

}
