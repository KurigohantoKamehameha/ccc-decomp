struct StatusMenu;
struct O;
typedef void (O::*Fn)();

extern "C" void StatusMenu_CallState(const void *f, StatusMenu *statusMenu)
{
    if (*((const Fn *)f))
        (((O *)statusMenu)->**((const Fn *)f))();
}
