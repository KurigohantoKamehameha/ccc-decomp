extern "C" int DialogBox_SetTextLayer(int, int, int, int);

extern "C" int GameUi_SetDialogTextLayer(int a, int b, int c, int d)
{
    return DialogBox_SetTextLayer(a, b, c, d);
}
