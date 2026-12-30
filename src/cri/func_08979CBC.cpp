struct FileCalls {
    int (*getStatus)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*close)(int);
    long long (*seek)(int, long long, int);
    int (*read)(int, void *, unsigned int);
    int (*write)(int, const void *, unsigned int);
};
extern "C" FileCalls *D_08A2B6D8;

extern "C" long long func_08979CBC(int file, long long offset, int origin)
{
    return D_08A2B6D8->seek(file, offset, origin);
}
