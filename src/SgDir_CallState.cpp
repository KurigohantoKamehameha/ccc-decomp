struct SgDir;
struct O;
typedef void (O::*Fn)();

extern "C" void SgDir_CallState(const SgDir *sgDir, SgDir *sgDir2)
{
    if (*((const Fn *)sgDir))
        (((O *)sgDir2)->**((const Fn *)sgDir))();
}
