struct O;
typedef void (O::*Fn)();

extern "C" void ItemMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
