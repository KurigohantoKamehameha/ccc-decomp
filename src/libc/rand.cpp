/* 0x0898CE5C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct _reent { char pad[0x58]; int next; };
extern "C" struct _reent *D_08A2BCA4;
extern "C" int rand(void){ struct _reent *r = D_08A2BCA4; r->next = r->next * 1103515245 + 12345; return r->next & 0x7fffffff; }
