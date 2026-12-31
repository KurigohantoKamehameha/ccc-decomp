// Threads, time and interrupts. The PSP has one processor and always runs the ready thread with the lowest priority number.
// Here every PSP thread is a thread of the machine, but only the one that holds the turn runs. The program's main thread
// hands out the turns. It also runs the interrupts, because windows and graphics want to stay on that thread.
#include "kernel.h"

#include "../compat/fast_forward.h"
#include "../platform/platform.h"
#include "ge.h"

#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VBLANK_HANDLERS 16
#define VBLANK_INTERRUPT 30
// While the game runs faster, nobody needs more pictures than it usually makes.
#define FAST_PICTURE_TIME 16000
// Compilers for other machines use more stack than the PSP's.
#define EXTRA_STACK 0x40000
// In millionths of a second
#define PAUSE_STEP 15000
#define SECOND 1000000
#define CLOSE_TIMEOUT 3000000
// The PSP needs about this long to put a thread to sleep and wake it. Loops in the game wait for 1 microsecond at a time.
#define SHORTEST_DELAY 200

typedef enum ThreadState {
    THREAD_DORMANT,
    THREAD_READY,
    THREAD_WAITING
} ThreadState;

typedef struct Thread {
    KernelObject object;
    ThreadState state;
    int priority;
    int stackSize;
    unsigned int readySince;
    int (*entry)(int, void *);
    int argumentSize;
    void *argument;
    PlatformSignal *turn;
    const void *waitingFor;
    uint64_t deadline;
    int waitsForCallbacks;
    int exitStatus;
    int deleteOnExit;
    jmp_buf exit;
} Thread;

typedef struct Callback {
    KernelObject object;
    int (*function)(int, int, void *);
    void *argument;
    int thread;
    int count;
    int value;
} Callback;

typedef struct VblankHandler {
    void (*function)(int, void *);
    void *argument;
    int enabled;
} VblankHandler;

static KernelObject *s_Objects;
static int s_LastId = 0x100;
static Thread *s_Current;
static PlatformSignal *s_MainTurn;
static unsigned int s_ReadyCounter;
static int s_InInterrupt;
static int s_Ended;
static uint64_t s_NextVblank;
static uint64_t s_NextPicture;
static uint32_t s_PictureTime = VBLANK_MICROSECONDS;
static uint64_t s_ShownPictureTime;
static int s_VblankCount;
static VblankHandler s_VblankHandlers[MAX_VBLANK_HANDLERS];
static int s_ExitCallback;
static uint64_t s_CloseTime;
// The game's clock: it showed s_GameMark when the platform's showed s_RealMark.
static uint64_t s_GameMark;
static uint64_t s_RealMark;
static int s_Speed = 1;

#ifdef CCC_CHECK_ADDRESSES
void Address_DoesNotFit(void)
{
    Platform_Fatal("an address does not fit into 4 bytes");
}
#endif

void Kernel_Log(const char *format, ...)
{
    char text[512];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    Platform_Log(text);
}

void *Kernel_NewObject(KernelKind kind, const char *name, int size)
{
    KernelObject *object = calloc(1, size);
    object->id = ++s_LastId;
    object->kind = kind;
    snprintf(object->name, sizeof(object->name), "%s", name ? name : "");
    object->next = s_Objects;
    s_Objects = object;
    return object;
}

void *Kernel_FindObject(KernelKind kind, int id)
{
    KernelObject *object = s_Objects;
    while (object && (object->id != id || object->kind != kind))
        object = object->next;
    return object;
}

void Kernel_DeleteObject(void *object)
{
    KernelObject **link = &s_Objects;
    while (*link && *link != object)
        link = &(*link)->next;
    if (*link) {
        *link = (*link)->next;
        free(object);
    }
}

uint64_t Kernel_GetTime(void)
{
    const uint64_t time = s_GameMark + (Platform_GetMicroseconds() - s_RealMark) * s_Speed;
    // A computer that is too slow for the full speed gets a lower one, instead of a game that lags behind its own clock.
    const uint64_t latest = s_NextVblank + VBLANK_MICROSECONDS;
    return s_Speed > 1 && time > latest ? latest : time;
}

static void SetSpeed(int speed)
{
    s_GameMark = Kernel_GetTime();
    s_RealMark = Platform_GetMicroseconds();
    s_Speed = speed;
}

int Kernel_GetSpeed(void)
{
    return s_Speed;
}

static void MakeReady(Thread *thread)
{
    thread->state = THREAD_READY;
    thread->waitingFor = 0;
    thread->readySince = ++s_ReadyCounter;
}

uint64_t Kernel_GetVblankTime(void)
{
    return s_NextVblank - VBLANK_MICROSECONDS;
}

uint64_t Kernel_GetPictureTime(void)
{
    return s_ShownPictureTime;
}

static Thread *PickThread(void)
{
    KernelObject *object;
    Thread *best = 0;
    for (object = s_Objects; object; object = object->next) {
        Thread *thread = (Thread *)object;
        if (object->kind != KERNEL_THREAD || thread->state != THREAD_READY)
            continue;
        if (!best || thread->priority < best->priority ||
            (thread->priority == best->priority && (int)(thread->readySince - best->readySince) < 0))
            best = thread;
    }
    return best;
}

static uint64_t GetNextEvent(void)
{
    KernelObject *object;
    uint64_t next = s_NextVblank < s_NextPicture ? s_NextVblank : s_NextPicture;
    for (object = s_Objects; object; object = object->next) {
        Thread *thread = (Thread *)object;
        if (object->kind == KERNEL_THREAD && thread->state == THREAD_WAITING && thread->deadline < next)
            next = thread->deadline;
    }
    return next;
}

// The clock of the game stands still as well.
static void Pause(void)
{
    const uint64_t time = Kernel_GetTime();
    while (Platform_WantsPause() && Platform_PumpEvents()) {
        Platform_UpdatePicture();
        Platform_Sleep(PAUSE_STEP);
    }
    s_GameMark = time;
    s_RealMark = Platform_GetMicroseconds();
}

static void HandleVblank(void)
{
    int i;
    s_VblankCount++;
    for (i = 0; i < MAX_VBLANK_HANDLERS; i++) {
        if (s_VblankHandlers[i].function && s_VblankHandlers[i].enabled)
            s_VblankHandlers[i].function(i, s_VblankHandlers[i].argument);
    }
    Kernel_Wake(&s_VblankCount);
    Audio_Play();
    if (Platform_WantsPause())
        Pause();
    if (Platform_PumpEvents()) {
        const int speed = Platform_WantsFast() && FastForward_IsPossible() ? FAST_FORWARD_SPEED : 1;
        if (speed != s_Speed)
            SetSpeed(speed);
        return;
    }
    if (!s_CloseTime) {
        s_CloseTime = Kernel_GetTime();
        Kernel_Notify(s_ExitCallback, 0);
    }
    if (!s_ExitCallback || Kernel_GetTime() - s_CloseTime > CLOSE_TIMEOUT)
        s_Ended = 1;
}

static void ShowPicture(void)
{
    if (g_Renderer->showNext)
        g_Renderer->showNext();
    if (s_Speed > 1) {
        static uint64_t last;
        const uint64_t now = Platform_GetMicroseconds();
        if (now - last < FAST_PICTURE_TIME)
            return;
        last = now;
    }
    Platform_UpdatePicture();
}

static void HandleEvents(void)
{
    KernelObject *object;
    uint64_t now = Kernel_GetTime();
    s_InInterrupt++;
    if (s_Speed > 1 && now == s_NextVblank + VBLANK_MICROSECONDS)
        SetSpeed(s_Speed);
    if (now >= s_NextPicture || now >= s_NextVblank) {
        s_ShownPictureTime = now >= s_NextVblank ? s_NextVblank : s_NextPicture;
        ShowPicture();
    }
    if (now >= s_NextVblank) {
        HandleVblank();
        s_NextVblank += VBLANK_MICROSECONDS;
        // After a long pause, such as a stop in the debugger, go on from now.
        if (now > s_NextVblank + 10 * VBLANK_MICROSECONDS)
            s_NextVblank = now + VBLANK_MICROSECONDS;
        s_NextPicture = s_NextVblank - VBLANK_MICROSECONDS;
    }
    // The last picture before a vertical blank comes together with it, so that both never drift apart.
    while (s_NextPicture <= now)
        s_NextPicture += s_PictureTime;
    if (s_NextPicture + s_PictureTime / 2 > s_NextVblank)
        s_NextPicture = s_NextVblank;
    for (object = s_Objects; object; object = object->next) {
        Thread *thread = (Thread *)object;
        if (object->kind == KERNEL_THREAD && thread->state == THREAD_WAITING && thread->deadline <= now)
            MakeReady(thread);
    }
    s_InInterrupt--;
}

static void GiveTurnBack(Thread *self)
{
    Platform_RaiseSignal(s_MainTurn);
    Platform_WaitSignal(self->turn);
}

int sceKernelCreateThread(const char *name, int (*entry)(int, void *), int priority, int stackSize, int attributes, void *option);
int sceKernelStartThread(int id, int size, const void *argument);

void Kernel_Run(int (*entry)(int, void *), int priority, int stackSize)
{
    s_MainTurn = Platform_NewSignal();
    s_NextVblank = Kernel_GetTime() + VBLANK_MICROSECONDS;
    s_NextPicture = s_NextVblank;
    s_InInterrupt++;
    sceKernelStartThread(sceKernelCreateThread("user_main", entry, priority, stackSize, 0, 0), 0, 0);
    s_InInterrupt--;
    while (!s_Ended) {
        Thread *next;
        HandleEvents();
        next = PickThread();
        if (next) {
            s_Current = next;
            Platform_RaiseSignal(next->turn);
            Platform_WaitSignal(s_MainTurn);
            s_Current = 0;
        } else {
            uint64_t event = GetNextEvent();
            uint64_t now = Kernel_GetTime();
            if (event > now)
                Platform_Sleep((uint32_t)(event - now + s_Speed - 1) / s_Speed);
        }
    }
}

void Kernel_SetPictureRate(int rate)
{
    s_PictureTime = rate <= 60 ? VBLANK_MICROSECONDS : VBLANK_MICROSECONDS * 60 / rate;
}

static int s_PictureCount;

void Kernel_CountPicture(void)
{
    s_PictureCount++;
}

int Kernel_GetPictureRate(void)
{
    static uint64_t since;
    static int rate;
    const uint64_t now = Platform_GetMicroseconds();
    if (now - since < SECOND)
        return rate;
    rate = (int)((s_PictureCount * (uint64_t)SECOND + (now - since) / 2) / (now - since));
    since = now;
    s_PictureCount = 0;
    return rate;
}

void Kernel_Exit(void)
{
    // The main thread forgets the current one as soon as it is on.
    Thread *self = s_Current;
    s_Ended = 1;
    Platform_RaiseSignal(s_MainTurn);
    for (;;)
        Platform_WaitSignal(self->turn);
}

void Kernel_LogThreads(void)
{
    static const char *states[] = {"dormant", "ready", "waiting"};
    KernelObject *object;
    for (object = s_Objects; object; object = object->next) {
        Thread *thread = (Thread *)object;
        if (object->kind == KERNEL_THREAD)
            Kernel_Log("thread %s: priority %d, %s", object->name, thread->priority, states[thread->state]);
    }
}

void Kernel_Enter(void)
{
    Thread *self = s_Current;
    Thread *next;
    if (s_InInterrupt || !self)
        return;
    next = PickThread();
    if ((next && next->priority < self->priority) || Kernel_GetTime() >= GetNextEvent())
        GiveTurnBack(self);
}

static int RunCallbacks(void)
{
    int count = 0;
    KernelObject *object = s_Objects;
    while (object) {
        Callback *callback = (Callback *)object;
        int times;
        object = object->next;
        if (callback->object.kind != KERNEL_CALLBACK || !callback->count || callback->thread != s_Current->object.id)
            continue;
        times = callback->count;
        callback->count = 0;
        count++;
        if (callback->function(times, callback->value, callback->argument))
            Kernel_DeleteObject(callback);
        // The list may have changed while the callback ran.
        object = s_Objects;
    }
    return count;
}

int Kernel_WaitFor(const void *object, uint64_t deadline, int runCallbacks)
{
    Thread *self = s_Current;
    if (s_InInterrupt || !self)
        Platform_Fatal("an interrupt tried to wait");
    if (runCallbacks && RunCallbacks())
        return Kernel_GetTime() < deadline;
    self->state = THREAD_WAITING;
    self->waitingFor = object;
    self->deadline = deadline;
    self->waitsForCallbacks = runCallbacks;
    GiveTurnBack(self);
    if (runCallbacks)
        RunCallbacks();
    return Kernel_GetTime() < deadline;
}

void Kernel_Wake(const void *waited)
{
    KernelObject *object;
    for (object = s_Objects; object; object = object->next) {
        Thread *thread = (Thread *)object;
        if (object->kind == KERNEL_THREAD && thread->state == THREAD_WAITING && thread->waitingFor == waited)
            MakeReady(thread);
    }
}

uint64_t Kernel_GetDeadline(const unsigned int *timeout)
{
    return timeout ? Kernel_GetTime() + *timeout : KERNEL_NO_DEADLINE;
}

void Kernel_Notify(int id, int value)
{
    Callback *callback = Kernel_FindObject(KERNEL_CALLBACK, id);
    Thread *thread;
    if (!callback)
        return;
    callback->count++;
    callback->value = value;
    thread = Kernel_FindObject(KERNEL_THREAD, callback->thread);
    if (thread && thread->state == THREAD_WAITING && thread->waitsForCallbacks)
        MakeReady(thread);
}

void Kernel_RunInterrupt(void (*handler)(int, void *, void *), int id, void *argument, void *extra)
{
    s_InInterrupt++;
    handler(id, argument, extra);
    s_InInterrupt--;
}

int Kernel_GetThreadId(void)
{
    return s_Current ? s_Current->object.id : 0;
}

int Kernel_GetVblankCount(void)
{
    return s_VblankCount;
}

void Kernel_WaitVblank(int runCallbacks)
{
    int count;
    Kernel_Enter();
    count = s_VblankCount;
    while (s_VblankCount == count)
        Kernel_WaitFor(&s_VblankCount, KERNEL_NO_DEADLINE, runCallbacks);
}

static Thread *FindThread(int id)
{
    return id ? Kernel_FindObject(KERNEL_THREAD, id) : s_Current;
}

static void RunThread(void *argument)
{
    Thread *self = argument;
    PlatformSignal *turn = self->turn;
    void *copy = 0;
    Platform_WaitSignal(turn);
    if (self->argument) {
        // On the stack its address fits into 4 bytes (Platform_NewLowMemory).
        copy = __builtin_alloca(self->argumentSize);
        memcpy(copy, self->argument, self->argumentSize);
        free(self->argument);
        self->argument = 0;
    }
    if (!setjmp(self->exit))
        self->exitStatus = self->entry(self->argumentSize, copy);
    self->turn = 0;
    self->state = THREAD_DORMANT;
    Kernel_Wake(self);
    if (self->deleteOnExit)
        Kernel_DeleteObject(self);
    Platform_DeleteSignal(turn);
    Platform_RaiseSignal(s_MainTurn);
}

int sceKernelCreateThread(const char *name, int (*entry)(int, void *), int priority, int stackSize, int attributes, void *option)
{
    Thread *thread = Kernel_NewObject(KERNEL_THREAD, name, sizeof(Thread));
    (void)attributes;
    (void)option;
    thread->entry = entry;
    thread->priority = priority;
    thread->stackSize = stackSize;
    return thread->object.id;
}

int sceKernelStartThread(int id, int size, const void *argument)
{
    Thread *thread = Kernel_FindObject(KERNEL_THREAD, id);
    if (!thread)
        return KERNEL_ERROR_UNKNOWN_THREAD;
    if (thread->state != THREAD_DORMANT)
        return KERNEL_ERROR_NOT_DORMANT;
    // The thread gets its own copy, as the caller's may be gone when it starts.
    thread->argumentSize = size;
    thread->argument = 0;
    if (size > 0 && argument) {
        thread->argument = malloc(size);
        memcpy(thread->argument, argument, size);
    }
    thread->turn = Platform_NewSignal();
    if (!Platform_StartThread(RunThread, thread, thread->stackSize + EXTRA_STACK))
        return KERNEL_ERROR_NO_MEMORY;
    MakeReady(thread);
    Kernel_Enter();
    return 0;
}

int sceKernelExitThread(int status)
{
    s_Current->exitStatus = status;
    longjmp(s_Current->exit, 1);
}

int sceKernelExitDeleteThread(int status)
{
    s_Current->deleteOnExit = 1;
    return sceKernelExitThread(status);
}

int sceKernelDeleteThread(int id)
{
    Thread *thread = Kernel_FindObject(KERNEL_THREAD, id);
    if (!thread)
        return KERNEL_ERROR_UNKNOWN_THREAD;
    if (thread->state != THREAD_DORMANT)
        return KERNEL_ERROR_NOT_DORMANT;
    Kernel_DeleteObject(thread);
    return 0;
}

int sceKernelWaitThreadEnd(int id, const unsigned int *timeout)
{
    uint64_t deadline = Kernel_GetDeadline(timeout);
    Kernel_Enter();
    for (;;) {
        Thread *thread = Kernel_FindObject(KERNEL_THREAD, id);
        if (!thread)
            return KERNEL_ERROR_UNKNOWN_THREAD;
        if (thread->state == THREAD_DORMANT)
            return thread->exitStatus;
        if (!Kernel_WaitFor(thread, deadline, 0))
            return KERNEL_ERROR_TIMEOUT;
    }
}

int sceKernelGetThreadId(void)
{
    return Kernel_GetThreadId();
}

int sceKernelGetThreadCurrentPriority(void)
{
    return s_Current ? s_Current->priority : 0;
}

int sceKernelChangeThreadPriority(int id, int priority)
{
    Thread *thread = FindThread(id);
    if (!thread)
        return KERNEL_ERROR_UNKNOWN_THREAD;
    thread->priority = priority;
    Kernel_Enter();
    return 0;
}

int sceKernelChangeCurrentThreadAttr(int remove, int add)
{
    (void)remove;
    (void)add;
    return 0;
}

static int Delay(unsigned int microseconds, int runCallbacks)
{
    static const char sleeping;
    uint64_t deadline = Kernel_GetTime() + (microseconds < SHORTEST_DELAY ? SHORTEST_DELAY : microseconds);
    while (Kernel_WaitFor(&sleeping, deadline, runCallbacks)) {
    }
    return 0;
}

int sceKernelDelayThread(unsigned int microseconds)
{
    return Delay(microseconds, 0);
}

int sceKernelDelayThreadCB(unsigned int microseconds)
{
    return Delay(microseconds, 1);
}

int sceKernelCreateCallback(const char *name, int (*function)(int, int, void *), void *argument)
{
    Callback *callback = Kernel_NewObject(KERNEL_CALLBACK, name, sizeof(Callback));
    callback->function = function;
    callback->argument = argument;
    callback->thread = Kernel_GetThreadId();
    return callback->object.id;
}

int sceKernelDeleteCallback(int id)
{
    Callback *callback = Kernel_FindObject(KERNEL_CALLBACK, id);
    if (!callback)
        return KERNEL_ERROR_UNKNOWN_CALLBACK;
    Kernel_DeleteObject(callback);
    return 0;
}

int sceKernelCheckCallback(void)
{
    Kernel_Enter();
    return RunCallbacks() > 0;
}

int sceKernelRegisterExitCallback(int id)
{
    s_ExitCallback = id;
    return 0;
}

int sceKernelExitGame(void)
{
    Kernel_Exit();
}

int sceKernelRegisterSubIntrHandler(int interrupt, int number, void (*function)(int, void *), void *argument)
{
    if (interrupt != VBLANK_INTERRUPT || number < 0 || number >= MAX_VBLANK_HANDLERS)
        Platform_Fatal("the game asked for an interrupt that is not written");
    s_VblankHandlers[number].function = function;
    s_VblankHandlers[number].argument = argument;
    s_VblankHandlers[number].enabled = 0;
    return 0;
}

int sceKernelEnableSubIntr(int interrupt, int number)
{
    (void)interrupt;
    s_VblankHandlers[number].enabled = 1;
    return 0;
}

int sceKernelReleaseSubIntrHandler(int interrupt, int number)
{
    (void)interrupt;
    s_VblankHandlers[number].function = 0;
    return 0;
}

// Interrupts only happen inside system calls, so there is nothing to hold back.
int sceKernelCpuSuspendIntr(void)
{
    return 1;
}

int sceKernelCpuResumeIntr(int state)
{
    (void)state;
    return 0;
}

unsigned int sceKernelGetSystemTimeLow(void)
{
    return (unsigned int)Kernel_GetTime();
}

long long sceKernelGetSystemTimeWide(void)
{
    return (long long)Kernel_GetTime();
}
