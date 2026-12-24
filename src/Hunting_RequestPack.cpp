extern "C" char D_089BC044[];
extern "C" char D_089BC030[];
extern "C" int Pak_Request(void *, int, int, int, int);

extern "C" void Hunting_RequestPack(int p0)
{
    if (!((p0 < 2) == 0)) {
        if (!(p0 < 0)) {
            Pak_Request((&D_089BC030), 0, -1, 0, 0);
            return;
        }
        return;
    }
    if (!((p0 < 4) == 0)) {
        Pak_Request((&D_089BC044), 0, -1, 0, 0);
        return;
    }
    return;
}
