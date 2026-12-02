/* 0x0882C4F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x50]; char v[4]; };
extern "C" void Camera_ApplyViewport(void*);
extern "C" void func_0882C4F0(S* s){ Camera_ApplyViewport(s->v); }
