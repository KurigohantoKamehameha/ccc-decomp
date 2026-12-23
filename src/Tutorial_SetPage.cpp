struct S { char p[0x48]; int page, state; };
extern "C" { void Tutorial_LoadPack(S *, int);
void Tutorial_SetPage(S *s, int page)
{
    int p = page;
    s->page = page;
    if (page < 0 || (int)p > 72) {
        s->state = 7;
    } else {
        s->state = 0;
        Tutorial_LoadPack(s, p);
    }
} }
