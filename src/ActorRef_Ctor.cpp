struct R { void* f0; };
extern "C" R* ActorRef_Ctor(R* r){ r->f0 = 0; return r; }
