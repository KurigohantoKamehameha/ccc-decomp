struct Menu;
struct O;
typedef void (O::*Fn)();

extern "C" void Shop_CallState(const void *f, Menu *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
