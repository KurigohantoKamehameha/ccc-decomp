struct O { int flags; int f4; void* f8; int pad[4]; void* f1C; };
extern "C" void Mem_FreeHeap3(void*);
extern "C" void Mem_Free(void*);
extern "C" void Mob_Delete(O* o){ if (o) { if (o->f1C) Mem_FreeHeap3(o->f1C); if (!(o->flags & 0x10) && o->f8) Mem_FreeHeap3(o->f8); Mem_Free(o); } }
