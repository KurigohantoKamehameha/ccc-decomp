struct Elem { void *ptr; int type; };
struct Vec { Elem *data; int count; };
extern "C" {
void func_089090D0(void *, int);
void func_0890912C(void *, int);
void func_08909188(void *, int);
void func_089091E4(void *, int);
void __vec_delete(void *, int, int, void (*)(void *), int, int);
void func_08908F7C(Vec *);
}
void func_08908F7C(Vec *v) {
    int i;
    for (i = v->count - 1; i >= 0; i--) {
        int type = v->data[i].type; void *p = v->data[i].ptr;
        if (p) {
            switch (type) {
            case 0: func_089090D0((void *)p, 3); break;
            case 1: func_0890912C((void *)p, 3); break;
            case 2: func_08909188((void *)p, 3); break;
            case 3: func_089091E4((void *)p, 3); break;
            }
            v->data[i].ptr = 0;
        }
        v->data[i].type = -1;
    }
    if (v->data) { __vec_delete(v->data, -1, 8, 0, 1, 0); v->data = 0; }
    v->count = 0;
}
