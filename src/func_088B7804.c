typedef struct R { short a; short b; int c; } R;
R *func_088B8A60(int *);
void func_088B7804(int *p, int a, int b)
{
    if (*p && a >= 0 && b >= 0) {
        R *r = func_088B8A60(p);
        if (r) {
            r->a = a;
            r->b = b;
            r->c = 0;
        }
    }
}
