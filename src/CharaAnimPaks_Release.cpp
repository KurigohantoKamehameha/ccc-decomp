extern "C" void CharaAnimPaks_Delete(void *);
struct E { int a, b, c; ~E(); void operator delete[](void *p) { CharaAnimPaks_Delete(p); } };
struct S { int cap; E *data; int count; };
inline E *Data(S *s) { if (s->data) return s->data; return 0; }
extern "C" void CharaAnimPaks_Release(S *s)
{
    if (s->data) {
        delete[] Data(s);
        s->data = 0;
    }
    s->count = 0;
    s->cap = 0;
}
