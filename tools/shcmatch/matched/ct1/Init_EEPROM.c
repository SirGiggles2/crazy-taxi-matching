void Init_EEPROM(void)
{
    { struct mv7 { int w[7]; }; *(struct mv7 *)(0x0C176744) = *(struct mv7 *)(0x0C089DC8); }
}
