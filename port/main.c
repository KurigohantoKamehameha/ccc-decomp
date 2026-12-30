#include "platform/platform.h"

int Game_Main(int argc, char **argv);

int main(int argc, char **argv)
{
    int result;
    if (!Platform_Init(argc, argv))
        return 1;
    result = Game_Main(argc, argv);
    Platform_Shutdown();
    return result;
}
