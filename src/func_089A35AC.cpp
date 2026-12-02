struct O;
typedef void (O::*Fn)();
extern "C" void func_089A35AC(const Fn *f, O *o){ if (*f) (o->**f)(); }
