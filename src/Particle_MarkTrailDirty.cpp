struct S { char pad[0x1A4]; void* v; };
extern "C" void Trail_MarkDirty(void*);
extern "C" void Particle_MarkTrailDirty(S* s){ Trail_MarkDirty(s->v); }
