extern "C" void func_0899FD28(void *);
struct E { int a, b, c; ~E(); void operator delete[](void *p) { func_0899FD28(p); } };
struct S { int cap; E *data; int count; };
inline E *Data(S *s) { if (s->data) return s->data; return 0; }
extern "C" void func_0880F730(S *s)
{
    if (s->data) {
        delete[] Data(s);
        s->data = 0;
    }
    s->count = 0;
    s->cap = 0;
}
