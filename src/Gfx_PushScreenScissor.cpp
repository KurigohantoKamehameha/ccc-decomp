extern "C" void Gfx_PushScissorRect(void *, void *, float, float, float, float);

extern "C" void Gfx_PushScreenScissor(void *a, void *b)
{
    Gfx_PushScissorRect(a, b, 0.0f, 0.0f, 480.0f, 272.0f);
}
