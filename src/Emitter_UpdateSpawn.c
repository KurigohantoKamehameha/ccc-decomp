struct O { char p[0x94]; char f94[0xA0 - 0x94]; unsigned short fA0; char q[0xD4 - 0xA2]; signed char fD4; char r[0xDA - 0xD5]; short fDA; };
int KeyAnim_IsConstant(void *); void Emitter_SpawnFromParent(struct O *); void Emitter_SpawnParticles(struct O *);
void Emitter_UpdateSpawn(struct O *o){ if (KeyAnim_IsConstant(o->f94) && o->fA0 == 0) { o->fD4 &= ~2; } else if (o->fDA >= 0) { Emitter_SpawnFromParent(o); } else { Emitter_SpawnParticles(o); } }
