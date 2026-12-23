typedef struct It { int key; int val; } It;
typedef struct S { void *f0; It *f4; int f8; } S;
int func_088F0138(void *, int);
void Motion_Relocate(It *);
const char *func_088F0230(void *, int);
int atoi(const char *);
void func_088F81C4(S *s)
{
    int i;
    if (s == 0) return;
    for (i = 0; i < s->f8; i++) {
        int k = func_088F0138(s->f0, i);
        if (k) {
            It *e;
            s->f4[i].key = k;
            Motion_Relocate(&s->f4[i]);
            e = &s->f4[i];
            e->val = atoi(func_088F0230(s->f0, i));
        }
    }
}
