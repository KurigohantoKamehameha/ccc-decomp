/* 0x089A35AC — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
extern "C" void func_089A35AC(const Fn *f, O *o){ if (*f) (o->**f)(); }

