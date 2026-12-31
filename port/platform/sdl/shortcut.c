// The shortcut on the desktop, which every system does in its own way.
#include "../platform.h"

#include <SDL3/SDL.h>

#define NAME "Fate Extra CCC"

int Platform_OpenWebPage(const char *address)
{
    return SDL_OpenURL(address);
}

int Platform_HasShortcuts(void)
{
#if defined(_WIN32) || defined(__linux__)
    return SDL_GetUserFolder(SDL_FOLDER_DESKTOP) != 0;
#else
    return 0;
#endif
}

#ifdef _WIN32
#define COBJMACROS
#include <windows.h>

#include <shlobj.h>

#define MOST_PATH 1024

static int WriteShortcut(IShellLinkW *link)
{
    WCHAR program[MOST_PATH], folder[MOST_PATH], place[MOST_PATH];
    IPersistFile *file;
    WCHAR *end;
    int isDone;
    const DWORD length = GetModuleFileNameW(0, program, MOST_PATH);
    if (!length || length >= MOST_PATH || FAILED(SHGetFolderPathW(0, CSIDL_DESKTOPDIRECTORY, 0, 0, place)))
        return 0;
    SDL_wcslcpy(folder, program, MOST_PATH);
    end = wcsrchr(folder, L'\\');
    if (end)
        *end = 0;
    SDL_wcslcat(place, L"\\" NAME ".lnk", MOST_PATH);
    if (FAILED(IShellLinkW_SetPath(link, program)) || FAILED(IShellLinkW_SetWorkingDirectory(link, folder)) ||
        FAILED(IShellLinkW_QueryInterface(link, &IID_IPersistFile, (void **)&file)))
        return 0;
    isDone = SUCCEEDED(IPersistFile_Save(file, place, TRUE));
    IPersistFile_Release(file);
    return isDone;
}

int Platform_MakeShortcut(void)
{
    const HRESULT started = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    IShellLinkW *link;
    int isDone = 0;
    if (SUCCEEDED(CoCreateInstance(&CLSID_ShellLink, 0, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&link))) {
        isDone = WriteShortcut(link);
        IShellLinkW_Release(link);
    }
    if (SUCCEEDED(started))
        CoUninitialize();
    return isDone;
}

#elif defined(__linux__)
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

// A quoted path in such a file has these letters marked, and % stands for something else.
static void WritePath(FILE *file, const char *path)
{
    for (; *path; path++) {
        if (SDL_strchr("\"`$\\", *path))
            fputs("\\\\", file);
        // This one is marked twice, once for the quotes and once for the file.
        if (*path == '\\')
            fputc('\\', file);
        if (*path == '%')
            fputc('%', file);
        fputc(*path, file);
    }
}

int Platform_MakeShortcut(void)
{
    const char *desktop = SDL_GetUserFolder(SDL_FOLDER_DESKTOP);
    char program[1024], place[1100];
    const ssize_t length = readlink("/proc/self/exe", program, sizeof(program) - 1);
    FILE *file;
    if (!desktop || length <= 0)
        return 0;
    program[length] = 0;
    SDL_snprintf(place, sizeof(place), "%s" NAME ".desktop", desktop);
    file = fopen(place, "w");
    if (!file)
        return 0;
    fputs("[Desktop Entry]\nType=Application\nName=Fate/Extra CCC\nCategories=Game;\nExec=\"", file);
    WritePath(file, program);
    fputs("\"\n", file);
    return !fclose(file) && !chmod(place, 0755);
}

#else
int Platform_MakeShortcut(void)
{
    return 0;
}
#endif
