struct O;
typedef void (O::*Fn)();
extern "C" void func_089A47D8(const Fn *f, O *o){ if (*f) (o->**f)(); }
