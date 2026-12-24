extern "C" char D_08A1FB54[];
extern "C" int Pak_Release(void *);

extern "C" int Title_ReleasePack(void)
{
    return Pak_Release(D_08A1FB54);
}
