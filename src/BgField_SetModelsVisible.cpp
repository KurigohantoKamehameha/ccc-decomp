extern "C" {

struct Unit {
    unsigned int flags;
    char pad0[0x151];
    bool visible;
    char pad1[0x6C0 - 0x156];
    bool Active() const { return flags & 1; }
    void SetVisible(int v) { visible = v; }
};
struct Units { char pad0[8]; Unit *list; };
void BgField_SetModelsVisible(Units *o, bool visible)
{
    for (int i = 0; i < 5; i++) {
        Unit *u = &o->list[i];
        if (u && u->Active()) u->SetVisible(visible);
    }
}

}
