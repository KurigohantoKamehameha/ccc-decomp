extern "C" int *File_Load(void *, int, int, int, int, int);

extern "C" void StringList_Load(char *name)
{
    int *r = File_Load(name, 0, 0, -1, 0, 0);
    r[1] = (int)(r + 2);
}
