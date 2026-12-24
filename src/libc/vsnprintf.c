struct Buffer { char *base; int size; };
struct File { char *cursor; int readLeft; int writeLeft; short flags; short file; struct Buffer buffer; int pad18[15]; int data; };
extern int D_08A2BCA4;
extern int vfprintf(struct File *, const char *, void *);

int vsnprintf(char *text, unsigned size, const char *format, void *arguments)
{
    struct File file;
    unsigned length;
    file.flags = 0x208;
    file.cursor = text;
    file.buffer.base = text;
    file.writeLeft = size;
    file.buffer.size = size;
    file.data = D_08A2BCA4;
    length = vfprintf(&file, format, arguments);
    if (length < size)
        *file.cursor = 0;
    else if (length > size)
        length = -1;
    return length;
}
