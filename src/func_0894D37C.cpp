extern "C" {
struct Q { char pad[0x240]; short f240; short Get() { return f240; } void Set(short v) { f240 = v; } };
struct S { short cur; short prev; short f4; short f6; short next; unsigned short wait; };
void func_0894D818(int);
Q *func_0894D820(int);
void func_0894D7F8(int);
void func_0894D37C(S *s)
{
    if (s == 0) return;
    func_0894D818(s->prev);
    if (s->prev == s->next) s->next = s->cur;
    if (s->cur >= 0) {
        Q *a = func_0894D820(s->cur);
        Q *b = func_0894D820(s->prev);
        a->Set(b->Get());
        s->f4 = b->f240;
        func_0894D7F8(s->prev);
        s->prev = s->cur;
    } else {
        Q *b = func_0894D820(s->prev);
        s->f6 = s->f4 = b->f240;
        func_0894D7F8(s->prev);
        s->prev = -1;
    }
    if (s->wait > 0) s->wait--;
}

}
