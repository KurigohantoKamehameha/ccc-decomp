extern "C" void ListCursor_Reset(void *, int, int, int);

extern "C" void *ListCursor_Ctor(void *cursor, int b, int c, int d)
{
    ListCursor_Reset(cursor, b, c, d);
    return cursor;
}
