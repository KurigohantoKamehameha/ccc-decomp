struct O;
typedef void (O::*Fn)();
extern "C" void func_089A198C(const Fn *f, O *o){ if (*f) (o->**f)(); }
