struct Stream {
    int type;
    char pad04[0x24];
    char data[8];
};

extern long long func_089834A8(void *);

int func_08975EA4(struct Stream *stream)
{
    if (stream->type == 18 && func_089834A8(stream->data) != 0)
        return 1;
    return 0;
}
