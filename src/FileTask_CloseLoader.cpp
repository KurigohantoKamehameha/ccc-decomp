extern "C" int g_FileTaskLoader;
extern "C" void File_WaitClose(int);
extern "C" void func_0897AC98(int);

extern "C" void FileTask_CloseLoader(void)
{
    File_WaitClose(g_FileTaskLoader);
    func_0897AC98(g_FileTaskLoader);
}
