struct Stream {
    int type;
    char pad04[0x24];
    char data[8];
};

extern long long func_08983588(void *);

int func_08975EF0(struct Stream *stream)
{
    if (stream->type == 18 && func_08983588(stream->data) != 0)
        return 1;
    return 0;
}
