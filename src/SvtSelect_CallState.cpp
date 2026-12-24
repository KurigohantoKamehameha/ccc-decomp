struct SvtSelect;
struct O;
typedef void (O::*Fn)();

extern "C" void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2)
{
    if (*((const Fn *)svtSelect))
        (((O *)svtSelect2)->**((const Fn *)svtSelect))();
}
