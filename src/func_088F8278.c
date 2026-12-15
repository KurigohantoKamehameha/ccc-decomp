typedef struct Arr { int used; int size; int *data; int fC; int owner; } Arr;
void *func_088E1A24(int, int);
void *func_088E1AAC(int, int);
void *Mem_New(int);
void *Mem_NewArray(int);
Arr *func_088F8278(int owner, int n, unsigned char pooled)
{
    Arr *a;
    int i;
    if (pooled) {
        a = func_088E1A24(sizeof(Arr), 1);
        a->data = func_088E1AAC(n * 4, 1);
    } else {
        a = Mem_New(sizeof(Arr));
        a->data = Mem_NewArray(n * 4);
    }
    a->owner = owner;
    a->used = 0;
    a->size = n;
    a->fC = 0;
    for (i = 0; i < n; i++) a->data[i] = 0;
    return a;
}
