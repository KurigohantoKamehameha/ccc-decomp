struct Panel;
struct O;
typedef void (O::*Fn)();

extern "C" void SaveMenu_CallState(const void *f, Panel *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
