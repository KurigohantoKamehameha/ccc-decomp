typedef struct It { int key; int val; } It;
typedef struct S { void *f0; It *f4; int f8; } S;
int func_088F0138(void *, int);
void func_088F1C70(int);
const char *func_088F0230(void *, int);
int atoi(const char *);
void func_088F28C0(S *s)
{
    int i;
    if (s == 0) return;
    for (i = 0; i < s->f8; i++) {
        s->f4[i].key = func_088F0138(s->f0, i);
        if (s->f4[i].key) {
            func_088F1C70(s->f4[i].key);
            s->f4[i].val = atoi(func_088F0230(s->f0, i));
        }
    }
}
