extern "C" int Emitter_DrawScreenParticles(int, int, int, int);

extern "C" int Emitter_DrawKind9(int a, int b, int c, int d)
{
    return Emitter_DrawScreenParticles(a, b, c, d);
}
