/* @unit 0C05EF3C-0C05EF68 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C05EF3C-0C05EF68: starts the voice of one Crazy Box game
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int *D_0c130ec8[];
void Voice_ShutUp(int no);
void Voice_Request(int *voice, int ch, int vol, int pan);

void Start_CrazyBox_Voice(int no)
{
    Voice_ShutUp(0);
    Voice_Request(D_0c130ec8[no], 0, 127, 0);
}
