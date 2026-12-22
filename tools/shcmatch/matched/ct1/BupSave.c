int BupSave(int a, int b, int c, int d)
{
    Date8 copy;
    struct { Date8 d; char x[4]; } date;

    syRtcGetDate(&date);
    copy = *(Date8 *)&date;
    return buSaveFile(a, b, c, d, &copy, 0x80000000);
}
