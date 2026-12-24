extern "C" int DialogBox_GetFrameLayer(int, int, int, int);

extern "C" int GameUi_GetDialogFrameLayer(int a, int b, int c, int d)
{
    return DialogBox_GetFrameLayer(a, b, c, d);
}
