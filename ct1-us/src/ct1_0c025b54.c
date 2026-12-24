/* @unit 0C025B54-0C025FD4 -macsave=1 -extra=a=400 -round=zero +r01 */
/* Crazy Taxi 1 US 0C025B54-0C025FD4: passengers: which stop signs and drop areas count in this game mode
 * First draft from consolesplayingconsoles/crazy-taxi-decomp (European release). */

typedef struct { float x, y, z; } VEC;
typedef struct { int i0[30]; VEC pos; char c84[216]; float speed; char c160[56]; short handle; } CAR;
typedef struct { int i0, kind; } INFO;
typedef struct { int i0[5]; INFO *info; CAR *car; int i1c[95]; int *dest; } KYAKU;
extern int CourseMode, MiniGame_No;
extern int D_0c2a6df4, D_0c2a6df8, D_0c1775a8, D_0c1ec4a8;
extern CAR D_0c176e4c[];
int CheckNumRideon(void);
int CheckKyakuArea(VEC *pos, int no);
float _builtin_fabsf(float x);
int IsBoyFriend(int kind, int young);

int kyakuStopAllowed(KYAKU *k, int no)
{
    return (CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10) && D_0c2a6df4 == no)
        || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == no && CheckNumRideon() == D_0c2a6df8)
        || (CourseMode == 0 && MiniGame_No == 15 && D_0c2a6df4 == 7)
        || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14)) && !(CourseMode == 0 && MiniGame_No == 15));
}

int kyakuStopAreaVisible(KYAKU *k)
{
    return (CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 14))
        || (CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(k->info->kind, 1))
        || (!(CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 14 || MiniGame_No == 8)) && D_0c1775a8 != 1);
}

int kyakuMiniGameAreaOk(KYAKU *k)
{
    return !(CourseMode == 2 && (MiniGame_No == 10 || MiniGame_No == 8))
        || (D_0c1ec4a8 == 1 && CourseMode == 2 && MiniGame_No == 8 && IsBoyFriend(k->info->kind, 1))
        || (D_0c1ec4a8 != 1 && CourseMode == 2 && MiniGame_No == 10)
        || (D_0c1ec4a8 == 1 && CourseMode == 2 && MiniGame_No == 10 && 0.15f > _builtin_fabsf(D_0c176e4c[0].speed) && 16.0f > _builtin_fabsf((float)D_0c176e4c[0].handle) && CheckKyakuArea(&D_0c176e4c[0].pos, D_0c2a6df4));
}

int kyakuInDestArea(KYAKU *k)
{
    return (((CourseMode == 2 && MiniGame_No == 11 && D_0c2a6df4 == *k->dest)
          || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == *k->dest && CheckNumRideon() == D_0c2a6df8)
          || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14 || MiniGame_No == 13)) && !(CourseMode == 0 && MiniGame_No == 15)))
         && CheckKyakuArea(&k->car->pos, *k->dest))
        || (CourseMode == 0 && MiniGame_No == 15 && D_0c2a6df4 == 7 && CheckKyakuArea(&k->car->pos, 7))
        || (CourseMode == 2 && MiniGame_No == 10 && CheckKyakuArea(&k->car->pos, D_0c2a6df4))
        || (CourseMode == 2 && MiniGame_No == 13 && k->car->pos.y > 130.0f);
}

int kyakuInDestArea2(KYAKU *k)
{
    return (((CourseMode == 2 && MiniGame_No == 11 && D_0c2a6df4 == *k->dest)
          || (CourseMode == 2 && MiniGame_No == 14 && D_0c2a6df4 == *k->dest && CheckNumRideon() == D_0c2a6df8)
          || (!(CourseMode == 2 && (MiniGame_No == 11 || MiniGame_No == 10 || MiniGame_No == 14)) && !(CourseMode == 0 && MiniGame_No == 15)))
         && CheckKyakuArea(&k->car->pos, *k->dest))
        || (CourseMode == 2 && MiniGame_No == 10 && CheckKyakuArea(&k->car->pos, D_0c2a6df4))
        || (CourseMode == 0 && MiniGame_No == 15 && CheckKyakuArea(&k->car->pos, 7));
}

int IsBoyFriend(int kind, int young)
{
    int base = 0;

    if (young) base = -23;
    return kind == base + 26 || kind == base + 33 || kind == base + 32 || kind == base + 52 || kind == base + 38;
}
