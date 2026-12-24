struct File { int handle; char pad04[0x2C]; long long size; };
extern long long func_08979CBC(int, int, long long, int);
extern int func_08979D0C(int, void *, int);

int func_0897998C(struct File *file, int a1, long long offset, long long count, void *buffer)
{
    int done;
    file->size = 0;
    if (func_08979CBC(file->handle, a1, offset, 0) < 0)
        return -1;
    done = func_08979D0C(file->handle, buffer, count);
    if (done < 0)
        return -1;
    file->size = done;
    return 0;
}
