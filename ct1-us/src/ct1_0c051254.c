/* @unit 0C051254-0C051350 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C051254-0C051350: draw a taxi with driver, passenger and four wheels on the select screen
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int body; int wheel[4]; VEC pos[4]; int i44[16]; } TAXI;       /* 132 bytes */
extern TAXI D_0c12f490[4];
extern int *D_0c12f6c0[12], *D_0c12f6f0[12];
void nlPushMatrix(int m);
void nlPopMatrix(int n);
void nlTranslateV(VEC *v);
void nlRotateAX(int a);
void nlObjPutUseViewMatrix(int model);

void nd_CarSel_PutCar(int car, short angle, int a, int b)
{
    TAXI *t = &D_0c12f490[car];

    nlPushMatrix(0);
    nlObjPutUseViewMatrix(t->body);
    nlObjPutUseViewMatrix(D_0c12f6c0[car][a]);
    nlObjPutUseViewMatrix(D_0c12f6f0[car][b]);
    nlPushMatrix(0);
    nlTranslateV(&t->pos[0]);
    nlRotateAX((unsigned short)angle);
    nlObjPutUseViewMatrix(t->wheel[0]);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&t->pos[1]);
    nlRotateAX((unsigned short)angle);
    nlObjPutUseViewMatrix(t->wheel[1]);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&t->pos[2]);
    nlRotateAX((unsigned short)angle);
    nlObjPutUseViewMatrix(t->wheel[2]);
    nlPopMatrix(1);
    nlPushMatrix(0);
    nlTranslateV(&t->pos[3]);
    nlRotateAX((unsigned short)angle);
    nlObjPutUseViewMatrix(t->wheel[3]);
    nlPopMatrix(1);
    nlPopMatrix(1);
}
