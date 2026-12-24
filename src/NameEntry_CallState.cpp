struct NameEntry;
struct O;
typedef void (O::*Fn)();

extern "C" void NameEntry_CallState(const void *f, NameEntry *nameEntry)
{
    if (*((const Fn *)f))
        (((O *)nameEntry)->**((const Fn *)f))();
}
