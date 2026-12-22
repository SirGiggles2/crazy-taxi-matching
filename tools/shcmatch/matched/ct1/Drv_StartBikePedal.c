void Drv_StartBikePedal(int i)
{
    Motion3 t;

    t = *(Motion3 *)0x0C0D3FD8;
    TaxiDriver.slot0 = 0x0C0D1EE0;
    TaxiDriver.slot1 = 0x0C0D1EE0;
    Drv_SetMotion(t.m[i], 0.0f);
    TaxiDriver.blend = 15.0f;
}
