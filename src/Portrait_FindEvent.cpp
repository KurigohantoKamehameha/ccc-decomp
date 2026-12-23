struct R { int key; int a; int b; };
extern "C" struct R D_089AFA90[1];
extern "C" struct R *Portrait_FindEvent(int k){ struct R *p = D_089AFA90; for (unsigned i = 0; i < 13; i++, p++) if (k == p->key) return p; return 0; }
