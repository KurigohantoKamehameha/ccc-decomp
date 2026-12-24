struct Sg;
struct O;
typedef void (O::*Fn)();

extern "C" void Sg_CallState(const void *f, Sg *sg)
{
    if (*((const Fn *)f))
        (((O *)sg)->**((const Fn *)f))();
}
