extern "C" int Surface_Ctor(int);

extern "C" int ItemMenuIcon_Ctor(int p0)
{
    Surface_Ctor(p0);
    Surface_Ctor((int)((char *)p0 + 80));
    return p0;
}
