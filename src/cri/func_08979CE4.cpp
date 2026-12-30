struct FileCalls {
    int (*getStatus)(const char *, void *);
    int (*open)(const char *, int, int);
    int (*close)(int);
    long long (*seek)(int, long long, int);
    int (*read)(int, void *, unsigned int);
    int (*write)(int, const void *, unsigned int);
};
extern "C" FileCalls *D_08A2B6D8;

extern "C" int func_08979CE4(int file, void *buffer, unsigned int size)
{
    return D_08A2B6D8->read(file, buffer, size);
}
