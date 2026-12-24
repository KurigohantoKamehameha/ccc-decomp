extern "C" int g_DialogTextLayer;

extern "C" void DialogBox_SetTextLayer(int x, int arg1, int arg2, int arg3)
{
    g_DialogTextLayer = x;
}
