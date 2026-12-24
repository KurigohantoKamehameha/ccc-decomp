int sceIoWrite(int, const void *, int);
int sceKernelStdin(void);
int sceKernelStdout(void);
int sceKernelStderr(void);

int Crt_Write(int fd, const void *buf, int n)
{
    int id;
    switch (fd) {
    case 0:
        id = sceKernelStdin();
        break;
    case 1:
        id = sceKernelStdout();
        break;
    case 2:
        id = sceKernelStderr();
        break;
    default:
        id = fd;
        break;
    }
    if (id < 0)
        return -9;
    return sceIoWrite(id, buf, n);
}
