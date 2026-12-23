struct K { int a; void* h; char pad[0x38]; int x[16]; int y[16]; };
extern "C" void Mob_UpdateParts(void*, int, int*, int*);
extern "C" void Mob_UpdateOwnerParts(K* k){ Mob_UpdateParts(k->h, 0, k->x, k->y); }
