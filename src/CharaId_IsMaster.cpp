extern "C" int CharaId_IsMaster(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 17) == 0) {
        return 0;
    }
    return 1;
}
