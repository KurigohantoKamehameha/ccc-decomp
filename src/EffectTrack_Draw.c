struct U { char p[0xA8]; int fA8; char q[0xEA - 0xAC]; unsigned short fEA; };
struct P { char p[8]; int f8; char q[0x13C - 0xC]; float f13C; };
struct O { char p[8]; short ids[0x21]; char r[0x4B - 0x4A]; unsigned char n; };
struct U *EmitterPool_Get(int); void Emitter_Draw(struct U *, int);
void EffectTrack_Draw(struct O *o, struct P *p){ int i; for (i = 0; i < o->n; i++) { struct U *u = EmitterPool_Get(o->ids[i]); if (!u) continue; if (u->fEA == 0) continue; if (u->fA8 == 3) continue; if (p->f13C == 0.0f && u->fA8 != 5) continue; Emitter_Draw(u, p->f8); } }
