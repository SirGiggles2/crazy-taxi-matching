/* @unit 0C0713E8-0C0714B8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C0713E8-0C0714B8: send the queued sound requests. */
/* First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c2ab820[3][72];       /* queues */
extern int D_0c2aba60[72];          /* the last queue again */
extern int *D_0c2abb8c[3];          /* read places */
extern int D_0c2abb98[3];           /* waiting */
int nlsndSeqRequest(int no);

void Sound_Execute(void)
{
    int i, ret, n;

    for (i = 0; i < 3; i++) {
        while (D_0c2abb98[i] > 0) {
            ret = nlsndSeqRequest(*D_0c2abb8c[i]);
            if (ret == -1) break;
            *D_0c2abb8c[i] = 0;
            D_0c2abb98[i]--;
            D_0c2abb8c[i]++;
            n = D_0c2abb8c[i] - D_0c2ab820[i];
            if (n >= 72 || n <= -72) {
                D_0c2abb8c[i] = D_0c2ab820[i];
            }
        }
        if (ret == -1) break;
    }
    for (i = 0; i < 72; i++) {
        D_0c2aba60[i] = 0;
    }
}
