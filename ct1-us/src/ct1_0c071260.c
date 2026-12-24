/* @unit 0C071260-0C0714B8 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C071260-0C0714B8: the sound request queues. */
/* First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

extern int D_0c2ab820[3][72];       /* queues */
extern int D_0c2aba60[72];          /* the last queue again */
extern int *D_0c2abb80[3];          /* write places */
extern int *D_0c2abb8c[3];          /* read places */
extern int D_0c2abb98[3];           /* waiting */
extern int D_0c1ebf54;
extern int D_0c2a2b10[];            /* as an array: Sega loads its address into r1 */
void nlsndIcsControl(int port, int cmd, int val);
void nlsndSystemControl(int port, int cmd, int val);
int nlsndSeqRequest(int no);
void SetAudio(void);
void SetSEvolume(void);

void Sound_Init(void)
{
    register int i;

    for (i = 0; i < 216; i++) {
        D_0c2ab820[0][i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_0c2abb8c[i] = D_0c2abb80[i] = D_0c2ab820[i];
        D_0c2abb98[i] = 0;
    }
    nlsndIcsControl(0, 0xA6, 0);
    nlsndIcsControl(1, 0xA6, 0);
    nlsndIcsControl(2, 0xA6, 0);
    nlsndIcsControl(3, 0xA6, 0);
    nlsndSystemControl(0, 0x1100A0, 0);
    nlsndSystemControl(1, 0x1100A0, 0);
    nlsndSystemControl(2, 0x1100A0, 0);
    nlsndSystemControl(3, 0x1100A0, 0);
    nlsndSystemControl(4, 0x1100A0, 0);
    nlsndSystemControl(5, 0x1100A0, 0);
    nlsndSystemControl(6, 0x1100A0, 0);
    nlsndSystemControl(7, 0x1100A0, 0);
    nlsndSystemControl(8, 0x1100A0, 0);
    nlsndSystemControl(0, 0x1A0, 117);
    SetAudio();
    SetSEvolume();
}

int Sound_Request(int no, int ch)
{
    if (D_0c1ebf54 == 1 && D_0c2a2b10[0] == 0) {
        if (*D_0c2abb80[ch] == 0) {
            *D_0c2abb80[ch] = no;
            D_0c2abb98[ch]++;
            D_0c2abb80[ch]++;
            if (D_0c2abb80[ch] - D_0c2ab820[ch] >= 72) D_0c2abb80[ch] = D_0c2ab820[ch];
        } else return 0;
    }
    return 1;
}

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
