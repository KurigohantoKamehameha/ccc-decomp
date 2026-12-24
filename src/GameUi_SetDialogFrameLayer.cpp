extern "C" int DialogBox_SetFrameLayer(int, int, int, int);

extern "C" int GameUi_SetDialogFrameLayer(int a, int b, int c, int d)
{
    return DialogBox_SetFrameLayer(a, b, c, d);
}
