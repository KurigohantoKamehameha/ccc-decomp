// Says where the program was when it crashes. Feed the addresses to `addr2line -fipe ccc`.
#define _GNU_SOURCE
#include "crash.h"

#ifdef _WIN32
#include <stdint.h>
#include <stdio.h>
#include <windows.h>

#ifdef _WIN64
#define STACK_REGISTER Rsp
#define PLACE_REGISTER Rip
#else
#define STACK_REGISTER Esp
#define PLACE_REGISTER Eip
#endif
#define MAX_LINES 40
#define MAX_WORDS 2048

// Without frame pointers the calls cannot be followed, so every word on the stack that points into the program is printed.
static LONG WINAPI LogCrash(EXCEPTION_POINTERS *info)
{
    const char *base = (const char *)GetModuleHandle(0);
    const IMAGE_NT_HEADERS *headers = (const IMAGE_NT_HEADERS *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
    const uintptr_t start = (uintptr_t)base + headers->OptionalHeader.BaseOfCode;
    const uintptr_t end = start + headers->OptionalHeader.SizeOfCode;
    const uintptr_t *stack = (const uintptr_t *)info->ContextRecord->STACK_REGISTER;
    int lines = 0;
    int i;
    fprintf(stderr, "crash %08lX, called from:\nccc [%p]\n", info->ExceptionRecord->ExceptionCode,
        (void *)info->ContextRecord->PLACE_REGISTER);
    for (i = 0; i < MAX_WORDS && lines < MAX_LINES && !IsBadReadPtr(stack + i, sizeof(*stack)); i++) {
        if (stack[i] >= start && stack[i] < end) {
            fprintf(stderr, "ccc [%p]\n", (void *)stack[i]);
            lines++;
        }
    }
    fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

__attribute__((constructor)) static void LogCrashes(void)
{
    SetUnhandledExceptionFilter(LogCrash);
}
#else
#include <execinfo.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/ucontext.h>
#include <unistd.h>

static int s_File = -1;

void Crash_SetFile(int file)
{
    s_File = file;
}

static void PrintCalls(void *const *calls, int count)
{
    backtrace_symbols_fd(calls, count, 2);
    if (s_File >= 0)
        backtrace_symbols_fd(calls, count, s_File);
}

// Prints where the program was, for `addr2line -fipe ccc`, and lets the crash happen.
static void LogCrash(int number, siginfo_t *info, void *context)
{
    static const char text[] = "crash, called from:\n";
    void *calls[32];
    signal(number, SIG_DFL);
#if defined(__i386__)
    // The rest does not work when the stack is damaged, so this comes first.
    calls[0] = (void *)((ucontext_t *)context)->uc_mcontext.gregs[REG_EIP];
    PrintCalls(calls, 1);
#elif defined(__x86_64__)
    // The game's code has no tables for following its calls, so every word on the stack that points into the program is printed.
    calls[0] = (void *)((ucontext_t *)context)->uc_mcontext.gregs[REG_RIP];
    PrintCalls(calls, 1);
    if (number != SIGABRT) {
        extern char __executable_start[], etext[];
        char *const *stack = (char *const *)((ucontext_t *)context)->uc_mcontext.gregs[REG_RSP];
        int i, lines = 0;
        for (i = 0; i < 1024 && lines < 32 && ((uintptr_t)(stack + i) & 0xFFFF); i++) {
            if (stack[i] >= __executable_start && stack[i] < etext) {
                calls[0] = stack[i];
                PrintCalls(calls, 1);
                lines++;
            }
        }
        raise(number);
        return;
    }
#elif defined(__aarch64__)
    // The calls that follow come from the frames that programs for this processor always keep.
#ifdef __APPLE__
    calls[0] = (void *)((ucontext_t *)context)->uc_mcontext->__ss.__pc;
#else
    calls[0] = (void *)((ucontext_t *)context)->uc_mcontext.pc;
#endif
    PrintCalls(calls, 1);
#endif
    (void)info;
    (void)context;
    if (s_File >= 0 && write(s_File, text, sizeof(text) - 1) < 0)
        s_File = -1;
    if (write(2, text, sizeof(text) - 1) > 0)
        PrintCalls(calls, backtrace(calls, 32));
    raise(number);
}

__attribute__((constructor)) static void LogCrashes(void)
{
    static const int crashes[] = {SIGSEGV, SIGFPE, SIGILL, SIGABRT, SIGBUS};
    struct sigaction action;
    void *unused;
    unsigned int i;
    // The first call loads a library, which must not happen inside the handler.
    backtrace(&unused, 1);
    memset(&action, 0, sizeof(action));
    action.sa_sigaction = LogCrash;
    action.sa_flags = SA_SIGINFO | SA_NODEFER;
    for (i = 0; i < sizeof(crashes) / sizeof(crashes[0]); i++)
        sigaction(crashes[i], &action, 0);
}
#endif
