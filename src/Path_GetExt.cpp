extern "C" char *Str_FindLast(const char *, int);

extern "C" char *Path_GetExt(const char *s)
{
    char *p = Str_FindLast(s, '.');
    if (p)
        p++;
    return p;
}
