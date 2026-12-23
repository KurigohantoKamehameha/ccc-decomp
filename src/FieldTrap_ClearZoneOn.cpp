struct X { char pad[0x160]; };
struct B { int a; unsigned int flags; };
struct D : X, B {};
extern "C" D *Field_Get();
extern "C" void FieldTrap_ClearZoneOn(void){ D *d = Field_Get(); if (d) { B *b = d; if (b) b->flags &= ~0x100000; } }
