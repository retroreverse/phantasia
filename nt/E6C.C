/* E6C.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part05[SEG6_OBJECT=14,__BORLANDC__=1024]: types and declarations ---- */

typedef struct p05g_ew6_player {
    char name /* +0x00 */[30];
    char description /* +0x1E */[21];
    long flags /* +0x33 */;                         /* 33: bit 1: in the game */
    double experience /* +0x37 */, level /* +0x3F */;           /* 37, 3f */
    double strength /* +0x47 */, sword /* +0x4F */, might /* +0x57 */;      /* 47, 4f, 57 */
    double energy /* +0x5F */, max_energy /* +0x67 */, shield /* +0x6F */;  /* 5f, 67, 6f */
    double quickness /* +0x77 */, quicksilver /* +0x7F */, speed /* +0x87 */; /* 77, 7f, 87 */
    double magic /* +0x8F */, mana /* +0x97 */, brains /* +0x9F */;         /* 8f, 97, 9f */
    double poison /* +0xA7 */, gold /* +0xAF */, gems /* +0xB7 */, sin /* +0xBF */;     /* a7, af, b7, bf */
    double x /* +0xC7 */, y /* +0xCF */;                        /* c7, cf */
    double bestowed /* +0xD7 */;                    /* d7 */
    char gapdf /* +0xDF */[8];
    short ring /* +0xE7 */, ring_left /* +0xE9 */, ring_in_use /* +0xEB */;   /* e7, e9, eb */
    long age /* +0xED */;                           /* ed */
    char gapf1 /* +0xF1 */[9];
    short charms /* +0xFA */;                         /* fa */
    char gapfc /* +0xFC */[4];
    short idle /* +0x100 */;                           /* 100 */
    short state /* +0x102 */, saved_state /* +0x104 */;             /* 102, 104 */
    short event /* +0x106 */;                          /* 106 */
    char gap108 /* +0x108 */[4];
    short blessing /* +0x10C */;                       /* 10c */
    char gap10e /* +0x10E */[12];
    double force_field /* +0x11A */;                 /* 11a */
    char gap122 /* +0x122 */[6];
    short tried /* +0x128 */;                          /* 128 */
    char enemy /* +0x12A */[102];                    /* 12a */
} p05g_EW6_PLAYER;




void far _loadds reset_idle_counters(void);
void far _loadds process_player_events(void);
void far _loadds start_game_timers(void);
void far _loadds reset_idle_counters(void);
void far _loadds process_player_events(void);
/* addresses first named by part05[SEG6_OBJECT=14,__BORLANDC__=1024]: declared with its types */
extern char far message_buffer[];
extern p05g_EW6_PLAYER * far scan_player;
extern p05g_EW6_PLAYER * far game_players;

/* macros of part05[SEG6_OBJECT=14,__BORLANDC__=1024] */
#define SCAN scan_player

/* 6:12E7  (part05[SEG6_OBJECT=14,__BORLANDC__=1024]) */
/*
 * Schedule the idle reset and character event timers.
 */
void far _loadds start_game_timers(void)
{
    rtkick(10, reset_idle_counters);
    rtkick(1, process_player_events);
}

/* 6:130F  (part05[SEG6_OBJECT=14,__BORLANDC__=1024]) */
/*
 * Clear idle counters for active characters and reschedule the timer.
 */
void far _loadds reset_idle_counters(void)
{
    int i;

    SCAN = game_players;
    for (i = 0; i < nterms; ++SCAN, ++i)
        if (SCAN->flags & 2)
            SCAN->idle = 0;
    rtkick(10, reset_idle_counters);
}

/* 6:1387  (part05[SEG6_OBJECT=14,__BORLANDC__=1024]) */
/*
 * Age active characters and deliver their pending royal or Valar events.
 */
void far _loadds process_player_events(void)
{
    int i;

    SCAN = game_players;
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
                        move_player(SCAN, 0.0, 0.0, 3);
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
                    sprintf(message_buffer, "\rThe king has bestowed %.0f gold pieces on you!\r", SCAN->bestowed);
                    prf("%s", message_buffer);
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
    rtkick(1, process_player_events);
}

typedef char assert_e6c_player_size[sizeof(p05g_EW6_PLAYER) == 400 ? 1 : -1];
