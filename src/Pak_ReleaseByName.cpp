extern "C" void *FileTask_Find(int);
extern "C" int FileTask_Cancel(void *);

extern "C" int Pak_ReleaseByName(int x)
{
    return FileTask_Cancel(FileTask_Find(x));
}
