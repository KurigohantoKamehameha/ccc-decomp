struct H { char p[0xC]; int fC; char q[4]; int f14; char r[8]; int f20; };
void DungeonMap_Relocate(struct H *h){ if (!h || (h->fC & 1)) return; h->f14 = h->f14 ? h->f14 + (int)&h->f14 : 0; h->f20 = h->f20 ? h->f20 + (int)&h->f20 : 0; h->fC |= 1; }
