/* E6A.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part05[SEG6_OBJECT=12,__BORLANDC__=1024]: types and declarations ---- */

typedef struct p05e_ew6_player {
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
} p05e_EW6_PLAYER;
typedef struct p05e_ew6_monster {
    short kind /* +0x00 */;
    double strength /* +0x02 */;                    /* 02 */
    double brains /* +0x0A */;                      /* 0a */
    double speed /* +0x12 */;                       /* 12 */
    double energy /* +0x1A */;                      /* 1a */
    double experience /* +0x22 */;                  /* 22 */
    double gap2a /* +0x2A */;
    double base_strength /* +0x32 */;               /* 32 */
    double base_speed /* +0x3A */;                  /* 3a */
    double max_speed /* +0x42 */;                   /* 42 */
    double base_energy /* +0x4A */;                 /* 4a */
    double melee /* +0x52 */, skirmish /* +0x5A */;             /* 52, 5a */
    short treasure /* +0x62 */;                       /* 62 */
    short special /* +0x64 */;                        /* 64 */
    char gap66 /* +0x66 */[26];
} p05e_EW6_MONSTER;





void far _loadds melee_attack(void);
void far _loadds skirmish_attack(void);
void far _loadds evade_monster(void);
void far _loadds unused_combat_action(void);
void far _loadds nick_monster(void);
void far _loadds outwit_monster(void);
void far _loadds use_combat_ring(void);

void far _loadds player_attack(int n);
void far _loadds melee_attack(void);
void far _loadds skirmish_attack(void);
void far _loadds evade_monster(void);
void far _loadds unused_combat_action(void);
void far _loadds nick_monster(void);
void far _loadds outwit_monster(void);
void far _loadds use_combat_ring(void);
void far _loadds cast_combat_spell(int n);
/* addresses first named by part05[SEG6_OBJECT=12,__BORLANDC__=1024]: declared with its types */
extern char far not_enough_mana_text[];
extern char far message_buffer[];
extern p05e_EW6_MONSTER * far current_monster;
extern p05e_EW6_MONSTER * far active_monsters;
extern p05e_EW6_PLAYER * far current_player;
extern double near attack_damage;

/* macros of part05[SEG6_OBJECT=12,__BORLANDC__=1024] */
#define PLAYER current_player
#define MONSTER current_monster
#define SELECT_MONSTER (current_monster = active_monsters + usrnum)
#define ROLL(base, range) floor((base) + (range) * game_random())
#define DAMAGE attack_damage

/* 6:0000  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Dispatch the player's selected combat action.
 */
void far _loadds player_attack(int n)
{
    switch (n) {
    case 1: melee_attack(); break;
    case 2: skirmish_attack(); break;
    case 3: evade_monster(); break;
    case 4: unused_combat_action(); break;
    case 5: nick_monster(); break;
    case 6: outwit_monster(); break;
    case 7: use_combat_ring(); break;
    }
}

/* 6:0059  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Roll a melee hit and wear down the monster's strength.
 */
void far _loadds melee_attack(void)
{
    SELECT_MONSTER;
    DAMAGE = ROLL(PLAYER->might / 2.0 + 5.0, PLAYER->might * 1.3)
           + (PLAYER->ring_in_use ? PLAYER->might : 0.0);
    MONSTER->melee += DAMAGE;
    MONSTER->strength = MONSTER->base_strength
        - MONSTER->melee / MONSTER->base_energy * MONSTER->base_strength / 4.0;
    damage_monster(DAMAGE);
}

/* 6:019E  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Roll a skirmish hit and wear down the monster's speed.
 */
void far _loadds skirmish_attack(void)
{
    SELECT_MONSTER;
    DAMAGE = ROLL(PLAYER->might / 3.0 + 3.0, PLAYER->might * 1.1)
           + (PLAYER->ring_in_use ? PLAYER->might : 0.0);
    MONSTER->skirmish += DAMAGE;
    MONSTER->max_speed = MONSTER->base_speed
        - MONSTER->skirmish / MONSTER->base_energy * MONSTER->base_speed / 4.0;
    damage_monster(DAMAGE);
}

/* 6:02E3  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Try to escape the monster using speed and brains.
 */
void far _loadds evade_monster(void)
{
    SELECT_MONSTER;
    if ((MONSTER->special == 4 || MONSTER->special == 16
         || game_random() * PLAYER->speed * PLAYER->brains
            > game_random() * MONSTER->speed * MONSTER->brains)
        && MONSTER->special != 3) {
        print_game_message("You got away!");
        end_encounter();
        move_current_player(0.0, 0.0, 2);
    } else
        print_game_message(spr("%s is still after you!", PLAYER->enemy));
}

/* 6:040B  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Leave the unused fourth combat action empty.
 */
void far _loadds unused_combat_action(void)
{
}

/* 6:0413  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Nick the monster for experience and risk making it faster.
 */
void far _loadds nick_monster(void)
{
    SELECT_MONSTER;
    DAMAGE = PLAYER->sword + 1.0;
    PLAYER->experience += floor(MONSTER->experience / 10.0);
    MONSTER->experience *= 0.92;
    MONSTER->max_speed += 2.0;
    MONSTER->speed = MONSTER->speed < 0.0 ? 0.0 : MONSTER->speed + 2.0;
    if (MONSTER->special == 4) {
        sprintf(message_buffer, "You hit %s %.0f times, and made him mad!", PLAYER->enemy, DAMAGE);
        print_game_message(spr("%s", message_buffer));
        PLAYER->quickness /= 2.0;
        move_current_player(0.0, 0.0, 3);
        end_encounter();
    } else
        damage_monster(DAMAGE);
}

/* 6:0608  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Try the encounter's one chance to ally or luck out.
 */
void far _loadds outwit_monster(void)
{
    SELECT_MONSTER;
    if (PLAYER->tried)
        print_game_message("You already tried that.");
    else {
        PLAYER->tried = 1;
        if (MONSTER->special == 23) {
            if (game_random() < PLAYER->sin / 100.0) {
                print_game_message(spr("%s accepted!", PLAYER->enemy));
                end_encounter();
            } else
                print_game_message("Nope, he's not interested.");
        } else if ((game_random() + 0.333) * PLAYER->brains
                   < (game_random() + 0.333) * MONSTER->brains)
            print_game_message(spr("You blew it, %s.", PLAYER->description));
        else {
            print_game_message("You made it!");
            end_encounter();
        }
    }
}

/* 6:0753  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Activate an owned ring for the encounter and count its remaining uses.
 */
void far _loadds use_combat_ring(void)
{
    if (PLAYER->ring) {
        if (PLAYER->ring_in_use)
            print_game_message("You're already using a ring");
        else {
            print_game_message("Now using ring.");
            PLAYER->ring_in_use = 1;
            if (PLAYER->ring != 2)
                --PLAYER->ring_left;
        }
    } else
        print_game_message("You don't have a ring to use!");
}

/* 6:07D1  (part05[SEG6_OBJECT=12,__BORLANDC__=1024]) */
/*
 * Check the spell's magic and mana requirements and apply its effect.
 */
void far _loadds cast_combat_spell(int n)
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
        print_game_message("Your magic level is too low for that spell!");
        return;
    }
    SELECT_MONSTER;
    if (MONSTER->special == 23 && n != 3) {
        print_game_message("You cannot cast that against him...");
        return;
    }
    switch (n) {
    case 1:                             /* all or nothing */
        if (game_random() < 0.25) {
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
        damage_monster(damage);
        break;
    case 2:                             /* magic bolt */
        mana = ROLL(PLAYER->mana / 10.0, PLAYER->mana / 2.0);
        PLAYER->mana -= mana;
        if (MONSTER->special == 4)
            damage = 0.0;
        else
            damage = mana * ROLL(15.0, sqrt(PLAYER->magic / 3.0 + 1.0));
        print_game_message("Magic Bolt fired!");
        damage_monster(damage);
        break;
    case 3:                             /* force field */
        if (PLAYER->mana < 30.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 30.0;
            PLAYER->force_field = (PLAYER->max_energy + PLAYER->shield) * 4.2 + 45.0;
            print_game_message("Force Field up.");
        }
        break;
    case 4:                             /* transform */
        if (PLAYER->mana < 50.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 50.0;
            kind = (int)ROLL(0.0, 100.0);
            strcpy(name, PLAYER->enemy);
            prepare_monster(kind);
            SELECT_MONSTER;
            print_game_message(spr("The %s transforms into %s!\r", name, PLAYER->enemy));
        }
        break;
    case 5:                             /* increase might */
        if (PLAYER->mana < 75.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 75.0;
            PLAYER->might += ((PLAYER->strength + PLAYER->sword) * 1.2 + 5.0 - PLAYER->might) / 2.0;
            sprintf(message_buffer, "Your strength increases to %.0f", PLAYER->might);
            print_game_message(spr("%s", message_buffer));
        }
        break;
    case 6:                             /* invisibility */
        if (PLAYER->mana < 90.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 90.0;
            PLAYER->speed += ((PLAYER->quickness + PLAYER->quicksilver) * 1.2 + 5.0 - PLAYER->speed) / 2.0;
            print_game_message("You begin to vanish...");
        }
        break;
    case 7:                             /* transport */
        if (PLAYER->mana < 125.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 125.0;
            if (PLAYER->brains + PLAYER->magic < MONSTER->experience / 200.0 * game_random()) {
                print_game_message("Transport backfired!");
                move_current_player(0.0, 0.0, 3);
                end_encounter();
            } else {
                print_game_message(spr("%s is transported.", PLAYER->enemy));
                if (game_random() < 0.3)
                    MONSTER->treasure = 0;
                MONSTER->energy = 0.0;
            }
        }
        break;
    case 8:                             /* paralyse */
        if (PLAYER->mana < 150.0)
            prf(not_enough_mana_text);
        else {
            PLAYER->mana -= 150.0;
            if (PLAYER->magic > MONSTER->experience / 1000.0 * game_random()) {
                print_game_message(spr("%s is held.", PLAYER->enemy));
                MONSTER->speed = -2.0;
            } else
                print_game_message("Monster unaffected.");
        }
        break;
    }
}

/* data segment 12, offset 0000 */
double near attack_damage = 0.0;

typedef char assert_e6a_player_size[sizeof(p05e_EW6_PLAYER) == 400 ? 1 : -1];
typedef char assert_e6a_mon_size[sizeof(p05e_EW6_MONSTER) == 128 ? 1 : -1];
