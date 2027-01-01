// Loads a short text from the web with what the system has for that, so that the program needs no library of its own.
#include "../platform.h"

#include <string.h>

// In seconds. Nobody waits for the answer, but it should not come in the middle of the game.
#define LONGEST_WAIT 15
#define AGENT "fate-extra-ccc"

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>

#define MOST_ADDRESS 256

static int ReadAnswer(HINTERNET request, char *text, int size)
{
    DWORD status = 0, statusSize = sizeof(status), got;
    int length = 0;
    if (!WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(request, 0))
        return 0;
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, 0, &status, &statusSize, 0) || status != 200)
        return 0;
    while (length < size - 1 && WinHttpReadData(request, text + length, (DWORD)(size - 1 - length), &got) && got)
        length += (int)got;
    text[length] = 0;
    return length;
}

int Platform_LoadWebText(const char *address, char *text, int size)
{
    WCHAR wide[MOST_ADDRESS], host[MOST_ADDRESS];
    URL_COMPONENTS parts = {sizeof(parts)};
    HINTERNET session, connection, request;
    int length = 0;
    parts.lpszHostName = host;
    parts.dwHostNameLength = MOST_ADDRESS;
    parts.dwUrlPathLength = (DWORD)-1;
    if (!MultiByteToWideChar(CP_UTF8, 0, address, -1, wide, MOST_ADDRESS) || !WinHttpCrackUrl(wide, 0, 0, &parts))
        return 0;
    session = WinHttpOpen(L"" AGENT, WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session)
        return 0;
    WinHttpSetTimeouts(session, LONGEST_WAIT * 1000, LONGEST_WAIT * 1000, LONGEST_WAIT * 1000, LONGEST_WAIT * 1000);
    connection = WinHttpConnect(session, host, parts.nPort, 0);
    if (connection) {
        request = WinHttpOpenRequest(connection, L"GET", parts.lpszUrlPath, 0, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (request) {
            length = ReadAnswer(request, text, size);
            WinHttpCloseHandle(request);
        }
        WinHttpCloseHandle(connection);
    }
    WinHttpCloseHandle(session);
    return length;
}

#elif defined(__unix__) || defined(__APPLE__)
#include <dlfcn.h>

// The numbers of libcurl's options, which never change. Without the library there is no answer.
#define OPTION_WRITEDATA 10001
#define OPTION_URL 10002
#define OPTION_TIMEOUT 13
#define OPTION_USERAGENT 10018
#define OPTION_FAILONERROR 45
#define OPTION_NOSIGNAL 99
#define OPTION_WRITEFUNCTION 20011

typedef struct Answer {
    char *text;
    int size, length;
} Answer;

static size_t TakePart(char *part, size_t one, size_t count, void *argument)
{
    Answer *answer = argument;
    size_t bytes = one * count;
    const size_t room = (size_t)(answer->size - 1 - answer->length);
    if (bytes > room)
        bytes = room;
    memcpy(answer->text + answer->length, part, bytes);
    answer->length += (int)bytes;
    // A smaller number than it gave ends the transfer.
    return bytes;
}

static void *OpenLibrary(void)
{
    static const char *const names[] = {"libcurl.so.4", "libcurl-gnutls.so.4", "/usr/lib/libcurl.4.dylib"};
    void *library = 0;
    size_t i;
    for (i = 0; !library && i < sizeof(names) / sizeof(names[0]); i++)
        library = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
    return library;
}

int Platform_LoadWebText(const char *address, char *text, int size)
{
    // Stays loaded: some versions keep threads that must not lose their code.
    void *library = OpenLibrary();
    Answer answer = {text, size, 0};
    void *(*start)(void);
    int (*set)(void *, int, ...);
    int (*perform)(void *);
    void (*end)(void *);
    void *request;
    if (!library)
        return 0;
    start = (void *(*)(void))dlsym(library, "curl_easy_init");
    set = (int (*)(void *, int, ...))dlsym(library, "curl_easy_setopt");
    perform = (int (*)(void *))dlsym(library, "curl_easy_perform");
    end = (void (*)(void *))dlsym(library, "curl_easy_cleanup");
    request = start && set && perform && end ? start() : 0;
    if (!request)
        return 0;
    set(request, OPTION_URL, address);
    set(request, OPTION_USERAGENT, AGENT);
    set(request, OPTION_TIMEOUT, (long)LONGEST_WAIT);
    set(request, OPTION_FAILONERROR, 1L);
    set(request, OPTION_NOSIGNAL, 1L);
    set(request, OPTION_WRITEFUNCTION, TakePart);
    set(request, OPTION_WRITEDATA, &answer);
    if (perform(request))
        answer.length = 0;
    end(request);
    text[answer.length] = 0;
    return answer.length;
}

#else
int Platform_LoadWebText(const char *address, char *text, int size)
{
    (void)address;
    (void)size;
    *text = 0;
    return 0;
}
#endif
