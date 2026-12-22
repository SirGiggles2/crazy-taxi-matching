int pdVmsLcdWrite1(int dev, void *data)
{
    int r;
    if (!pdVmsLcdIsReady(dev))
        return -2;
    r = kdSetBlockWrite(dev, 4, 0, 0, 0, data, 48);
    if (r < 0)
        return -1;
    return 0;
}
