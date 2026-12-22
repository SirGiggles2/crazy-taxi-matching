int kmiWaitForFinishDMA(a4)
int a4;
{
    while (kmiQueryFinishDMA(a4) != 1) {
    }
    return 0x1;
}
