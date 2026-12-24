struct Arr {
    int a, b, c;
    unsigned short stride;
    unsigned short x;
    char data[1];
};

extern "C" char *Table_GetRow(Arr *p, int i)
{
    char *base = p->data;
    return base + p->stride * i;
}
