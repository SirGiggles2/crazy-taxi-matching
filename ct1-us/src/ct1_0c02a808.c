/* @unit 0C02A808-0C02A814 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C02A808-0C02A814: start of the game program */

void MainLoop(void);

void thunk_MainLoop(void)
{
    MainLoop();
}
