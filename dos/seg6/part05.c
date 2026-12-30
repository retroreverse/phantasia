/* part05: code segment 6, the four source files that follow part04's in the original.
 * Each is one object with its own data segment (12-15); SEG6_OBJECT selects it.
 * Text and floating-point constants are written as the literals the original had. */
#include <stdio.h>

#if SEG6_OBJECT == 12 || SEG6_OBJECT == 14
extern void far prf(char *, ...);
extern char far ew_buffer[];
#pragma option -a-
/* one player: 400 bytes (the parts of it this segment uses) */
typedef struct ew6_player {
    char name[30];
    char description[21];
    long flags;                         /* 33: bit 1: in the game */
    double experience, level;           /* 37, 3f */
    double strength, sword, might;      /* 47, 4f, 57 */
    double energy, max_energy, shield;  /* 5f, 67, 6f */
    double quickness, quicksilver, speed; /* 77, 7f, 87 */
    double magic, mana, brains;         /* 8f, 97, 9f */
    double poison, gold, gems, sin;     /* a7, af, b7, bf */
    double x, y;                        /* c7, cf */
    double bestowed;                    /* d7 */
    char gapdf[8];
    int ring, ring_left, ring_in_use;   /* e7, e9, eb */
    long age;                           /* ed */
    char gapf1[9];
    int charms;                         /* fa */
    char gapfc[4];
    int idle;                           /* 100 */
    int state, saved_state;             /* 102, 104 */
    int event;                          /* 106 */
    char gap108[4];
    int blessing;                       /* 10c */
    char gap10e[12];
    double force_field;                 /* 11a */
    char gap122[6];
    int tried;                          /* 128 */
    char enemy[102];                    /* 12a */
} EW6_PLAYER;

/* the monster a player fights: 128 bytes */
typedef struct ew6_monster {
    int kind;
    double strength;                    /* 02 */
    double brains;                      /* 0a */
    double speed;                       /* 12 */
    double energy;                      /* 1a */
    double experience;                  /* 22 */
    double gap2a;
    double base_strength;               /* 32 */
    double base_speed;                  /* 3a */
    double max_speed;                   /* 42 */
    double base_energy;                 /* 4a */
    double melee, skirmish;             /* 52, 5a */
    int treasure;                       /* 62 */
    int special;                        /* 64 */
    char gap66[26];
} EW6_MONSTER;
#pragma option -a.
#endif

#if SEG6_OBJECT == 12
/* ---- 6:0000-114B, data segment 12: what the player does in a fight ---- */
extern EW6_PLAYER * far ew_current_player;
extern EW6_MONSTER * far ew_sessions;
extern EW6_MONSTER * far ew_current_session;
extern int far usrnum;
extern char far ew_no_mana[];
extern char * far spr(char *, ...);
extern char * far strcpy(char *, const char *);
extern double far floor(double);
extern double far sqrt(double);
extern double far ewe_seg4_022d(void);
extern void far ewe_seg4_097b(double, double, int);
extern void far ewe_seg4_3a69(char *);
extern void far ewe_seg5_1202(void);
extern void far ewe_seg5_125a(double);
extern void far ewe_seg5_14cd(int);

void far _loadds ewe_seg6_0059(void);
void far _loadds ewe_seg6_019e(void);
void far _loadds ewe_seg6_02e3(void);
void far _loadds ewe_seg6_040b(void);
void far _loadds ewe_seg6_0413(void);
void far _loadds ewe_seg6_0608(void);
void far _loadds ewe_seg6_0753(void);

#define PLAYER ew_current_player
#define MONSTER ew_current_session
#define SELECT_MONSTER (ew_current_session = ew_sessions + usrnum)
#define ROLL(base, range) floor((base) + (range) * ewe_seg4_022d())

extern double near ew_s12_0000;         /* the damage done */
#ifdef SEG6_STANDALONE
double near ew_s12_0000 = 0;
#endif
#define DAMAGE ew_s12_0000

void far _loadds ewe_seg6_0000(int n)
{
    switch (n) {
    case 1: ewe_seg6_0059(); break;
    case 2: ewe_seg6_019e(); break;
    case 3: ewe_seg6_02e3(); break;
    case 4: ewe_seg6_040b(); break;
    case 5: ewe_seg6_0413(); break;
    case 6: ewe_seg6_0608(); break;
    case 7: ewe_seg6_0753(); break;
    }
}

/* 6:0059: melee. */
void far _loadds ewe_seg6_0059(void)
{
    SELECT_MONSTER;
    DAMAGE = ROLL(PLAYER->might / 2.0 + 5.0, PLAYER->might * 1.3)
           + (PLAYER->ring_in_use ? PLAYER->might : 0.0);
    MONSTER->melee += DAMAGE;
    MONSTER->strength = MONSTER->base_strength
        - MONSTER->melee / MONSTER->base_energy * MONSTER->base_strength / 4.0;
    ewe_seg5_125a(DAMAGE);
}

/* 6:019E: skirmish. */
void far _loadds ewe_seg6_019e(void)
{
    SELECT_MONSTER;
    DAMAGE = ROLL(PLAYER->might / 3.0 + 3.0, PLAYER->might * 1.1)
           + (PLAYER->ring_in_use ? PLAYER->might : 0.0);
    MONSTER->skirmish += DAMAGE;
    MONSTER->max_speed = MONSTER->base_speed
        - MONSTER->skirmish / MONSTER->base_energy * MONSTER->base_speed / 4.0;
    ewe_seg5_125a(DAMAGE);
}

/* 6:02E3: evade. */
void far _loadds ewe_seg6_02e3(void)
{
    SELECT_MONSTER;
    if ((MONSTER->special == 4 || MONSTER->special == 16
         || ewe_seg4_022d() * PLAYER->speed * PLAYER->brains
            > ewe_seg4_022d() * MONSTER->speed * MONSTER->brains)
        && MONSTER->special != 3) {
        ewe_seg4_3a69("You got away!");
        ewe_seg5_1202();
        ewe_seg4_097b(0.0, 0.0, 2);
    } else
        ewe_seg4_3a69(spr("%s is still after you!", PLAYER->enemy));
}

/* 6:040B: cast a spell (done by the spell's own command). */
void far _loadds ewe_seg6_040b(void)
{
}

/* 6:0413: nick. */
void far _loadds ewe_seg6_0413(void)
{
    SELECT_MONSTER;
    DAMAGE = PLAYER->sword + 1.0;
    PLAYER->experience += floor(MONSTER->experience / 10.0);
    MONSTER->experience *= 0.92;
    MONSTER->max_speed += 2.0;
    MONSTER->speed = MONSTER->speed < 0.0 ? 0.0 : MONSTER->speed + 2.0;
    if (MONSTER->special == 4) {
        sprintf(ew_buffer, "You hit %s %.0f times, and made him mad!", PLAYER->enemy, DAMAGE);
        ewe_seg4_3a69(spr("%s", ew_buffer));
        PLAYER->quickness /= 2.0;
        ewe_seg4_097b(0.0, 0.0, 3);
        ewe_seg5_1202();
    } else
        ewe_seg5_125a(DAMAGE);
}

/* 6:0608: luckout. */
void far _loadds ewe_seg6_0608(void)
{
    SELECT_MONSTER;
    if (PLAYER->tried)
        ewe_seg4_3a69("You already tried that.");
    else {
        PLAYER->tried = 1;
        if (MONSTER->special == 23) {
            if (ewe_seg4_022d() < PLAYER->sin / 100.0) {
                ewe_seg4_3a69(spr("%s accepted!", PLAYER->enemy));
                ewe_seg5_1202();
            } else
                ewe_seg4_3a69("Nope, he's not interested.");
        } else if ((ewe_seg4_022d() + 0.333) * PLAYER->brains
                   < (ewe_seg4_022d() + 0.333) * MONSTER->brains)
            ewe_seg4_3a69(spr("You blew it, %s.", PLAYER->description));
        else {
            ewe_seg4_3a69("You made it!");
            ewe_seg5_1202();
        }
    }
}

/* 6:0753: use the ring. */
void far _loadds ewe_seg6_0753(void)
{
    if (PLAYER->ring) {
        if (PLAYER->ring_in_use)
            ewe_seg4_3a69("You're already using a ring");
        else {
            ewe_seg4_3a69("Now using ring.");
            PLAYER->ring_in_use = 1;
            if (PLAYER->ring != 2)
                --PLAYER->ring_left;
        }
    } else
        ewe_seg4_3a69("You don't have a ring to use!");
}

/* 6:07D1: throw a spell. */
void far _loadds ewe_seg6_07d1(int n)
{
    double damage, mana;
    int kind, cannot = 0;
    char name[26];

    switch (n) {
    case 1: if (PLAYER->magic < 0.0) cannot = 1; break;
    case 2: if (PLAYER->magic < 5.0) cannot = 1; break;
    case 3: if (PLAYER->magic < 15.0) cannot = 1; break;
    case 4: if (PLAYER->magic < 25.0) cannot = 1; break;
    case 5: if (PLAYER->magic < 35.0) cannot = 1; break;
    case 6: if (PLAYER->magic < 45.0) cannot = 1; break;
    case 7: if (PLAYER->magic < 60.0) cannot = 1; break;
    case 8: if (PLAYER->magic < 75.0) cannot = 1; break;
    default: cannot = 1;
    }
    if (cannot == 1) {
        ewe_seg4_3a69("Your magic level is too low for that spell!");
        return;
    }
    SELECT_MONSTER;
    if (MONSTER->special == 23 && n != 3) {
        ewe_seg4_3a69("You cannot cast that against him...");
        return;
    }
    switch (n) {
    case 1:                             /* all or nothing */
        if (ewe_seg4_022d() < 0.25) {
            damage = MONSTER->energy * 1.01 + 1.0;
            if (MONSTER->special == 4)
                damage *= 0.9;
        } else {
            MONSTER->base_strength = MONSTER->strength *= 2.0;
            MONSTER->max_speed *= 2.0;
            MONSTER->base_speed *= 2.0;
            MONSTER->speed = MONSTER->speed * 2.0 < 1.0 ? 1.0 : MONSTER->speed * 2.0;
        }
        if (PLAYER->mana >= 1.0)
            PLAYER->mana -= 1.0;
        ewe_seg5_125a(damage);
        break;
    case 2:                             /* magic bolt */
        mana = ROLL(PLAYER->mana / 10.0, PLAYER->mana / 2.0);
        PLAYER->mana -= mana;
        if (MONSTER->special == 4)
            damage = 0.0;
        else
            damage = mana * ROLL(15.0, sqrt(PLAYER->magic / 3.0 + 1.0));
        ewe_seg4_3a69("Magic Bolt fired!");
        ewe_seg5_125a(damage);
        break;
    case 3:                             /* force field */
        if (PLAYER->mana < 30.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 30.0;
            PLAYER->force_field = (PLAYER->max_energy + PLAYER->shield) * 4.2 + 45.0;
            ewe_seg4_3a69("Force Field up.");
        }
        break;
    case 4:                             /* transform */
        if (PLAYER->mana < 50.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 50.0;
            kind = (int)ROLL(0.0, 100.0);
            strcpy(name, PLAYER->enemy);
            ewe_seg5_14cd(kind);
            SELECT_MONSTER;
            ewe_seg4_3a69(spr("The %s transforms into %s!\r", name, PLAYER->enemy));
        }
        break;
    case 5:                             /* increase might */
        if (PLAYER->mana < 75.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 75.0;
            PLAYER->might += ((PLAYER->strength + PLAYER->sword) * 1.2 + 5.0 - PLAYER->might) / 2.0;
            sprintf(ew_buffer, "Your strength increases to %.0f", PLAYER->might);
            ewe_seg4_3a69(spr("%s", ew_buffer));
        }
        break;
    case 6:                             /* invisibility */
        if (PLAYER->mana < 90.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 90.0;
            PLAYER->speed += ((PLAYER->quickness + PLAYER->quicksilver) * 1.2 + 5.0 - PLAYER->speed) / 2.0;
            ewe_seg4_3a69("You begin to vanish...");
        }
        break;
    case 7:                             /* transport */
        if (PLAYER->mana < 125.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 125.0;
            if (PLAYER->brains + PLAYER->magic < MONSTER->experience / 200.0 * ewe_seg4_022d()) {
                ewe_seg4_3a69("Transport backfired!");
                ewe_seg4_097b(0.0, 0.0, 3);
                ewe_seg5_1202();
            } else {
                ewe_seg4_3a69(spr("%s is transported.", PLAYER->enemy));
                if (ewe_seg4_022d() < 0.3)
                    MONSTER->treasure = 0;
                MONSTER->energy = 0.0;
            }
        }
        break;
    case 8:                             /* paralyse */
        if (PLAYER->mana < 150.0)
            prf(ew_no_mana);
        else {
            PLAYER->mana -= 150.0;
            if (PLAYER->magic > MONSTER->experience / 1000.0 * ewe_seg4_022d()) {
                ewe_seg4_3a69(spr("%s is held.", PLAYER->enemy));
                MONSTER->speed = -2.0;
            } else
                ewe_seg4_3a69("Monster unaffected.");
        }
        break;
    }
}
#endif

#if SEG6_OBJECT == 13
/* ---- 6:114B-12E7, data segment 13: word wrap and centring ---- */
extern char * far spr(char *, ...);
extern char * far strchr(const char *, int);
extern char * far strcat(char *, const char *);
extern unsigned char far _ctype[];
#define isspace(c) (_ctype[(c) + 1] & 1)

int far _loadds ewe_seg6_11a3(unsigned char *s);

/* 6:114B: break the text into lines no longer than the width. */
char * far _loadds ewe_seg6_114b(char *s, unsigned width)
{
    unsigned i = 0, start = 0, n;

    while ((n = ewe_seg6_11a3((unsigned char *)&s[i + start])) != 0) {
        if (i + n < width)
            i += n;
        else {
            s[start + i] = '\n';
            start += i + 1;
            i = 0;
        }
    }
    return s;
}

/* 6:11A3: length of the next word with the white space before it. */
#pragma option -Og
int far _loadds ewe_seg6_11a3(unsigned char *s)
{
    int i = 0, n = 0;

    if (!*s)
        return 0;
    while (isspace(s[i])) {
        if (s[i] == '\r')
            s[i] = ' ';
        n++;
        i++;
    }
    while (s[i] && !isspace(s[i++]))
        n++;
    return n;
}

#pragma option -O-g

/* 6:1228: centre each line of the text in the width. */
char * far _loadds ewe_seg6_1228(char *s, unsigned width)
{
    char *p, *q;
    unsigned pad;
    char buf[1024];
    int done = 0, len;

    buf[0] = 0;
    ewe_seg6_114b(s, width);
    for (p = s; !done; p = q + 1) {
        q = strchr(p, '\r');
        if (q == 0) {
            done = 1;
            q = strchr(p, 0);
        }
        len = q - p;
        pad = (width - len) >> 1;
        strcat(buf, spr("\r%*c%*.*s", pad, ' ', len, len, p));
    }
    return buf;
}
#endif

#if SEG6_OBJECT == 14
/* ---- 6:12E7-17CE, data segment 14: the timed work on all players ---- */
extern EW6_PLAYER * far ew_scan_player;
extern EW6_PLAYER * far ew_players;
extern int far nterms;
extern void far rtkick(int, void (far *)());
extern void far outprf(int);
extern void far clrprf(void);
extern void far ewe_seg4_0f60(EW6_PLAYER *, double, double, int);

void far _loadds ewe_seg6_130f(void);
void far _loadds ewe_seg6_1387(void);
#define SCAN ew_scan_player

/* 6:12E7 */
void far _loadds ewe_seg6_12e7(void)
{
    rtkick(10, ewe_seg6_130f);
    rtkick(1, ewe_seg6_1387);
}

/* 6:130F: every ten seconds. */
void far _loadds ewe_seg6_130f(void)
{
    int i;

    SCAN = ew_players;
    for (i = 0; i < nterms; ++SCAN, ++i)
        if (SCAN->flags & 2)
            SCAN->idle = 0;
    rtkick(10, ewe_seg6_130f);
}

/* 6:1387: every second: age the players and do what others did to them. */
void far _loadds ewe_seg6_1387(void)
{
    int i;

    SCAN = ew_players;
    for (i = 0; i < nterms; ++SCAN, ++i) {
        if (SCAN->flags & 2) {
            ++SCAN->age;
            if (SCAN->event) {
                switch (SCAN->event) {
                case 9:
                    SCAN->sin -= 0.25;
                    SCAN->energy = SCAN->max_energy + SCAN->shield;
                    prf("\rYou've been healed by the Valar!\r");
                    break;
                case 3:
                    prf("\rThe King has transported you! ");
                    if (SCAN->charms > 0) {
                        prf("But your charms saved you...\r");
                        --SCAN->charms;
                    } else {
                        prf("\r");
                        ewe_seg4_0f60(SCAN, 0.0, 0.0, 3);
                    }
                    break;
                case 5:
                    prf("\rYou've been cursed! ");
                    if (SCAN->blessing) {
                        prf("But your blessing saved you...\r");
                        SCAN->blessing = 0;
                    } else {
                        prf("\r");
                        SCAN->poison += 2.0;
                        SCAN->energy = 10.0;
                        SCAN->max_energy *= 0.95;
                        SCAN->state = 2;
                    }
                    break;
                case 7:
                    prf("\rYou've been blessed by the Valar.\r");
                    SCAN->energy = (SCAN->max_energy *= 1.05) + SCAN->shield;
                    SCAN->mana += 500.0;
                    SCAN->strength += 0.5;
                    SCAN->brains += 0.5;
                    SCAN->magic += 0.5;
                    SCAN->poison = SCAN->poison > 0.5 ? 0.5 : SCAN->poison;
                    break;
                case 4:
                    sprintf(ew_buffer, "\rThe king has bestowed %.0f gold pieces on you!\r", SCAN->bestowed);
                    prf("%s", ew_buffer);
                    SCAN->gold = SCAN->bestowed + SCAN->gold;
                    SCAN->bestowed = 0.0;
                    break;
                }
                SCAN->event = 0;
                outprf(i);
                clrprf();
            }
        }
    }
    rtkick(1, ewe_seg6_1387);
}
#endif

#if SEG6_OBJECT == 15
/* ---- 6:17CE-1937, data segment 15: the serial number as text ---- */
extern char far bturno[];
extern long far atol(const char *);
extern char near ew_s15_0000[16];
#ifdef SEG6_STANDALONE
char near ew_s15_0000[16] = {0};
#endif

char * far _loadds ewe_seg6_183e(long n);

/* 6:17CE */
char * far _loadds ewe_seg6_17ce(void)
{
    ew_s15_0000[0] = '6';
    ew_s15_0000[1] = 'A';
    ew_s15_0000[2] = '2';
    ew_s15_0000[3] = '4';
    ew_s15_0000[4] = '3';
    ew_s15_0000[5] = 'F';
    ew_s15_0000[6] = 'D';
    ew_s15_0000[7] = '1';
    ew_s15_0000[8] = '9';
    ew_s15_0000[9] = 'E';
    ew_s15_0000[10] = 'B';
    ew_s15_0000[11] = '5';
    ew_s15_0000[12] = '8';
    ew_s15_0000[13] = 'C';
    ew_s15_0000[14] = '0';
    ew_s15_0000[15] = '7';
    return ewe_seg6_183e(atol(bturno));
}

/* 6:183E: eight digits of the number through the table. */
char * far _loadds ewe_seg6_183e(long n)
{
    char *p = "        \0";

    p[0] = ew_s15_0000[(int)(n >> 28) & 15];
    p[1] = ew_s15_0000[(int)(n >> 24) & 15];
    p[2] = ew_s15_0000[(int)(n >> 20) & 15];
    p[3] = ew_s15_0000[(int)(n >> 16) & 15];
    p[4] = ew_s15_0000[(int)(n >> 12) & 15];
    p[5] = ew_s15_0000[(int)(n >> 8) & 15];
    p[6] = ew_s15_0000[(int)(n >> 4) & 15];
    p[7] = ew_s15_0000[(int)(n >> 2) & 15];
    return p;
}
#endif
