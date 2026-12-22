/* @unit 0C039978-0C039994  */
/* Twin of ct2-us/src/ct2_0c031450.c; the same code with CT1's work area address, names and declarations. */
int syCfgInit(int);
int syCfgExit(void);

int CfgInit(void)
{
    return syCfgInit(0x0C2841F0);
}

int thunk_syCfgExit(void)
{
    return syCfgExit();
}
