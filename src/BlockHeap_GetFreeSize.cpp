struct O { int a, b, f8; };
extern "C" int BlockHeap_GetFreeSize(O* o){ return o->f8; }
