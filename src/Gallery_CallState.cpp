struct GalleryScreen;
struct O;
typedef void (O::*Fn)();

extern "C" void Gallery_CallState(const void *f, GalleryScreen *galleryScreen)
{
    if (*((const Fn *)f))
        (((O *)galleryScreen)->**((const Fn *)f))();
}
