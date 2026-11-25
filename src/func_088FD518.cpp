/* 0x088FD518 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies the 32-slot id set and three fields from another object. */
struct S { char pad[0x88]; int n88; int a8C[32]; char p2[0x148 - 0x10C]; int f148; char p3[0x1A0 - 0x14C]; int f1A0; char p4[0x1B0 - 0x1A4]; int f1B0; };
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_088FD518(S* d, S* s){ memcpy(d->a8C, s->a8C, 0x80); d->n88 = s->n88; d->f148 = s->f148; d->f1A0 = s->f1A0; d->f1B0 = s->f1B0; }
