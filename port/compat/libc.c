// What the game takes from its own C library and the platform's does not have, or does differently.
void Platform_Fatal(const char *text);
float atan2f(float y, float x);

// The original generator: other libraries give other numbers, and on Windows only 15 bits.
static unsigned int s_RandState;

void srand(unsigned int seed)
{
    s_RandState = seed;
}

int rand(void)
{
    s_RandState = s_RandState * 1103515245 + 12345;
    return s_RandState & 0x7FFFFFFF;
}

char *Port_CopyText(char *to, const char *from)
{
    char *at = to;
    while ((*at++ = *from++)) {
    }
    return to;
}

void bzero(void *to, unsigned int size)
{
    __builtin_memset(to, 0, size);
}

float func_089896DC(float y, float x)
{
    return atan2f(y, x);
}

// The PSP has no double unit, so these were calls: add, subtract, negate.
double func_089948A0(double a, double b)
{
    return a + b;
}

double func_08994908(double a, double b)
{
    return a - b;
}

double func_089952BC(double a)
{
    return -a;
}

// The original start-up code, called at the beginning of Game_Main: runs the constructors of the game's global objects.
extern void (*const g_PortConstructors[])(void);

void func_08988230(void)
{
    int i;
    for (i = 0; g_PortConstructors[i]; i++)
        g_PortConstructors[i]();
}

// Written once and never read, so the original linker dropped it.
float g_NearPlane = 0;

void _pure_error_(void)
{
    Platform_Fatal("a virtual function without a body was called");
}

int __abort_execution(int code)
{
    (void)code;
    Platform_Fatal("the original C++ runtime stopped the program");
    return 0;
}

void __already_marked_for_destruction(void)
{
    Platform_Fatal("an object was registered for destruction twice");
}

#if __SIZEOF_POINTER__ > 4
// Helpers of 32-bit compilers. A table of the game points to them.
long long __divdi3(long long a, long long b)
{
    return a / b;
}

unsigned long long __udivdi3(unsigned long long a, unsigned long long b)
{
    return a / b;
}

unsigned long long __umoddi3(unsigned long long a, unsigned long long b)
{
    return a % b;
}
#endif
