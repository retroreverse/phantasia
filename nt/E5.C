/* E5.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part04[PART04_SEG5=1,__BORLANDC__=1024]: types and declarations ---- */







typedef struct p04b_ew_session {
    unsigned char bytes /* +0x00 */[128];
} p04b_EW_SESSION;



typedef struct p04b_ew_encounter_player {
    char p0 /* +0x00 */[95];
    double health /* +0x5F */;
    char p67 /* +0x67 */[32];
    double speed /* +0x87 */;
    char p8f /* +0x8F */[107];
    short lives /* +0xFA */;
    char pfc /* +0xFC */[6];
    short state /* +0x102 */;
    char p104 /* +0x104 */[8];
    short charm /* +0x10C */, virgin /* +0x10E */;
    char p110 /* +0x110 */[2];
    double level /* +0x112 */, battle_value /* +0x11A */;
    char p122 /* +0x122 */[6];
    short battle_flag /* +0x128 */;
    char monster_name /* +0x12A */[102];
} p04b_EW_ENCOUNTER_PLAYER;
typedef struct p04b_ew_encounter_session {
    char p0 /* +0x00 */[18];
    double speed /* +0x12 */;
    char p1a /* +0x1A */[8];
    double reward /* +0x22 */;
    char p2a /* +0x2A */[24];
    double max_speed /* +0x42 */;
    char p4a /* +0x4A */[26];
    short monster_type /* +0x64 */;
} p04b_EW_ENCOUNTER_SESSION;








extern void far monster_attack(void);
extern int far choose_monster(void);
extern void far prepare_monster(int);
extern void far end_encounter(void);
void far _loadds monster_encounter(int monster);
extern void far _loadds end_encounter(void);
typedef struct p04b_ew_recovery_player {
    unsigned char prefix /* +0x00 */[71];
    double strength /* +0x47 */;
    unsigned char gap4f /* +0x4F */[16];
    double current_health /* +0x5F */;
    double base_health /* +0x67 */;
    double bonus_health /* +0x6F */;
    unsigned char middle /* +0x77 */[24];
    double magic /* +0x8F */;
    double mana /* +0x97 */;
    double brains /* +0x9F */;
    double recovery /* +0xA7 */;
    unsigned char suffix /* +0xAF */[16];
    double sin /* +0xBF */;
    unsigned char gapc7 /* +0xC7 */[45];
    short player_class /* +0xF4 */;
    unsigned char gapf6 /* +0xF6 */[4];
    short charms /* +0xFA */;
    short amulets /* +0xFC */;
    unsigned char gapfe /* +0xFE */[20];
    double level /* +0x112 */;
    unsigned char gap11a /* +0x11A */[12];
    short special_random /* +0x126 */;
} p04b_EW_RECOVERY_PLAYER;



void far _loadds survive_curse(void);
extern void far _loadds scramble_stats(void);
extern void far copy_monster_name(void);
int far _loadds choose_monster(void);
typedef struct p04b_ew_combat_session {
    char prefix /* +0x00 */[26];
    double health /* +0x1A */, reward /* +0x22 */, chance /* +0x2A */;
    char gap32 /* +0x32 */[48];
    short treasure /* +0x62 */, monster_type /* +0x64 */;
    char name /* +0x66 */[26];
} p04b_EW_COMBAT_SESSION;
typedef struct p04b_ew_combat_player {
    char prefix /* +0x00 */[30];
    char name /* +0x1E */[25];
    double experience /* +0x37 */;
    char gap3f /* +0x3F */[172];
    short combat_flag /* +0xEB */;
    char gaped /* +0xED */[35];
    short blind /* +0x110 */;
    double level /* +0x112 */;
    char gap11a /* +0x11A */[16];
    char monster_name /* +0x12A */[102];
} p04b_EW_COMBAT_PLAYER;






extern void far find_treasure(void);
typedef struct p04b_ew_attack_player {
    char p0 /* +0x00 */[55];
    double experience /* +0x37 */;
    char p3f /* +0x3F */[8];
    double strength /* +0x47 */, sword /* +0x4F */, battle_strength /* +0x57 */, health /* +0x5F */, base_health /* +0x67 */, shield /* +0x6F */;
    double quick /* +0x77 */;
    char p7f /* +0x7F */[24];
    double mana /* +0x97 */, brains /* +0x9F */, poison /* +0xA7 */, gold /* +0xAF */, gems /* +0xB7 */;
    char pbf /* +0xBF */[40];
    short ring /* +0xE7 */;
    char pe9 /* +0xE9 */[2];
    short ring_flag /* +0xEB */;
    char ped /* +0xED */[11];
    short crowns /* +0xF8 */;
    char pfa /* +0xFA */[4];
    short holy_water /* +0xFE */;
    char p100 /* +0x100 */[10];
    short palantir /* +0x10A */;
    char p10c /* +0x10C */[4];
    short blind /* +0x110 */;
    double level /* +0x112 */, battle_value /* +0x11A */;
    char p122 /* +0x122 */[8];
    char monster_name /* +0x12A */[102];
} p04b_EW_ATTACK_PLAYER;
typedef struct p04b_ew_attack_monster {
    short unused /* +0x00 */;
    double strength /* +0x02 */, brains /* +0x0A */, speed /* +0x12 */, health /* +0x1A */, reward /* +0x22 */, chance /* +0x2A */;
    double original_strength /* +0x32 */, last_speed /* +0x3A */, max_speed /* +0x42 */, original_health /* +0x4A */;
    double damage /* +0x52 */, spell_damage /* +0x5A */;
    short treasure /* +0x62 */, monster_type /* +0x64 */;
    char name /* +0x66 */[26];
} p04b_EW_ATTACK_MONSTER;



























extern void far scramble_stats(void);
void far _loadds monster_attack(void);
void far _loadds end_encounter(void);
void far _loadds scramble_stats(void);
void far _loadds damage_monster(double hits);
typedef struct p04b_ew_monster_record {
    short unused /* +0x00 */;
    double strength /* +0x02 */, brains /* +0x0A */, speed /* +0x12 */, health /* +0x1A */, reward /* +0x22 */, chance /* +0x2A */;
    double original_strength /* +0x32 */, last_speed /* +0x3A */, max_speed /* +0x42 */, original_health /* +0x4A */;
    double damage /* +0x52 */, spell_damage /* +0x5A */;
    short treasure /* +0x62 */, monster_type /* +0x64 */;
    char name /* +0x66 */[26];
} p04b_EW_MONSTER_RECORD;
typedef struct p04b_ew_monster_player {
    char p0 /* +0x00 */[87];
    double strength /* +0x57 */, health /* +0x5F */, base_health /* +0x67 */, bonus_health /* +0x6F */;
    char p77 /* +0x77 */[16];
    double speed /* +0x87 */;
    char p8f /* +0x8F */[16];
    double brains /* +0x9F */;
    char pa7 /* +0xA7 */[77];
    short player_class /* +0xF4 */;
    char pf6 /* +0xF6 */[26];
    short blind /* +0x110 */;
    double level /* +0x112 */;
    char p11a /* +0x11A */[16];
    char monster_name /* +0x12A */[102];
} p04b_EW_MONSTER_PLAYER;


void far _loadds prepare_monster(int monster);
void far _loadds copy_monster_name(void);
typedef struct p04b_ew_treasure_player {
    char p0 /* +0x00 */[55];
    double experience /* +0x37 */, rank /* +0x3F */, sword_bonus /* +0x47 */, sword /* +0x4F */, strength /* +0x57 */;
    double health /* +0x5F */, base_health /* +0x67 */, shield /* +0x6F */, boots /* +0x77 */, quicksilver /* +0x7F */, speed /* +0x87 */;
    double magic /* +0x8F */, mana /* +0x97 */, brains /* +0x9F */, poison /* +0xA7 */, gold /* +0xAF */, gems /* +0xB7 */, sin /* +0xBF */, x /* +0xC7 */, y /* +0xCF */;
    char pd7 /* +0xD7 */[16];
    short ring /* +0xE7 */, ring_duration /* +0xE9 */;
    char peb /* +0xEB */[8];
    unsigned char race /* +0xF3 */;
    short player_class /* +0xF4 */, pf6 /* +0xF6 */, crowns /* +0xF8 */, charms /* +0xFA */, amulets /* +0xFC */, holy_water /* +0xFE */;
    char p100 /* +0x100 */[10];
    short palantir /* +0x10A */, blessed /* +0x10C */, virgin /* +0x10E */, blind /* +0x110 */;
    double level /* +0x112 */, battle_value /* +0x11A */;
} p04b_EW_TREASURE_PLAYER;
typedef struct p04b_ew_treasure_race {
    char p0 /* +0x00 */[32];
    short ring_duration /* +0x20 */;
    char p22 /* +0x22 */[144];
} p04b_EW_TREASURE_RACE;








































void far _loadds find_treasure(void);
void far _loadds survive_curse(void);
/* addresses first named by part04[PART04_SEG5=1,__BORLANDC__=1024]: declared with its types */
extern p04b_EW_TREASURE_RACE far race_templates[];
extern char far already_better_text[];
extern char far message_buffer[];
extern p04b_EW_SESSION * far current_monster;
extern p04b_EW_SESSION * far active_monsters;
extern p04b_EW_SESSION * far monster_templates;
extern struct p04b_ew_recovery_player * far current_player;
extern int near encounter_count;

/* macros of part04[PART04_SEG5=1,__BORLANDC__=1024] */
#define ENCOUNTER ((p04b_EW_ENCOUNTER_PLAYER *)current_player)
#define ENEMY ((p04b_EW_ENCOUNTER_SESSION *)current_monster)
#define ATTACKER ((p04b_EW_ATTACK_MONSTER *)current_monster)
#define DEFENDER ((p04b_EW_ATTACK_PLAYER *)current_player)
#define ATTACK_MESSAGE(text) print_game_message((char *)spr(text, DEFENDER->monster_name))
#define ATTACK_AMOUNT(text) { sprintf(message_buffer, text, DEFENDER->monster_name, amount); print_game_message((char *)spr("%s", message_buffer)); }
#define ORDINARY_ATTACK (game_random() * ATTACKER->strength + 0.5)
#define COMBAT ((p04b_EW_COMBAT_SESSION *)current_monster)
#define FIGHTER ((p04b_EW_COMBAT_PLAYER *)current_player)
#define MONSTER ((p04b_EW_MONSTER_RECORD *)current_monster)
#define HUNTER ((p04b_EW_MONSTER_PLAYER *)current_player)
#define TREASURE ((p04b_EW_TREASURE_PLAYER *)current_player)
#define LOOT ((p04b_EW_MONSTER_RECORD *)current_monster)

/* 5:0000  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Start an encounter or let the current monster take its turn.
 */
void far _loadds monster_encounter(int monster)
{
    int selected;
    if (ENCOUNTER->state == 5) {
        monster_attack();
        if (ENCOUNTER->health <= 0.0) {
            end_encounter();
            character_death(ENCOUNTER->monster_name);
        }
    } else {
        change_play_state(5);
        ENCOUNTER->battle_value = 0.0;
        if (monster >= 0) selected = monster;
        else selected = choose_monster();
        prepare_monster(selected);
        current_monster = &active_monsters[usrnum];
        ENCOUNTER->battle_flag = 0;
        if (ENEMY->monster_type == 23)
            print_game_message((char *)spr("You've encountered %s, Bane of the Council and Valar.", ENCOUNTER->monster_name));
        if (ENEMY->monster_type == 1) {
            if (ENCOUNTER->virgin) {
                print_game_message((char *)spr("You just subdued %s, thanks to the virgin.", ENCOUNTER->monster_name));
                ENCOUNTER->virgin = 0;
                end_encounter();
                return;
            } else {
                print_game_message((char *)spr("You just saw %s running away!", ENCOUNTER->monster_name));
                end_encounter();
                return;
            }
        }
        sprintf(message_buffer, "You are being attacked by %s, EXP: %.0f (Size: %.0f)", ENCOUNTER->monster_name,
                ENEMY->reward, ENCOUNTER->level);
        print_game_message((char *)spr("%s", message_buffer));
        if (ENEMY->monster_type == 4 && ENCOUNTER->charm && ENCOUNTER->lives > 0) {
            print_game_message((char *)spr("You just overpowered %s!", ENCOUNTER->monster_name));
            ENCOUNTER->charm = 0;
            --ENCOUNTER->lives;
            end_encounter();
            return;
        }
        ENEMY->speed = ENEMY->speed + 1.0 < ENEMY->max_speed
                     ? ENEMY->speed + 1.0 : ENEMY->max_speed;
        if (game_random() * ENEMY->speed > game_random() * ENCOUNTER->speed &&
            ENEMY->monster_type != 4 && ENEMY->monster_type != 16)
            monster_attack();
        if (ENCOUNTER->health <= 0.0) {
            end_encounter();
            character_death(ENCOUNTER->monster_name);
        }
    }
}

/* 5:0386  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Choose a monster using the character's level and encounter flags.
 */
int far _loadds choose_monster(void)
{
    if (current_player->player_class == 3)
        return floor(0.0 + game_random() * 100.0);
    else if (current_player->special_random)
        return floor(0.0 + game_random() * 15.0);
    else if (current_player->level > 24.0)
        return floor(14.0 + game_random() * 86.0);
    else if (current_player->level > 15.0)
        return floor(0.0 + game_random() * 50.0)
             + floor(14.0 + game_random() * 37.0);
    else if (current_player->level > 8.0)
        return floor(0.0 + game_random() * 50.0)
             + floor(14.0 + game_random() * 26.0);
    else if (current_player->level > 3.0)
        return floor(14.0 + game_random() * 50.0);
    else
        return floor(14.0 + game_random() * 25.0);
}

/* 5:0518  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Apply the monster's special attack or its ordinary damage roll.
 * Both gotos share the ordinary attack expression so its literal stays last (sic).
 */
void far _loadds monster_attack(void)
{
    double amount;
    current_monster = &active_monsters[usrnum];
    switch (ATTACKER->monster_type) {
    case 4:
        amount = (DEFENDER->health + DEFENDER->battle_value) * 1.02;
        break;
    case 16:
        print_game_message((char *)(char *)"Shrieeeek!!  You scared it!");
        end_encounter();
        goto ordinary;
    case 8:
        amount = floor(10.0 + game_random() * ATTACKER->strength);
        amount = DEFENDER->experience < amount ? DEFENDER->experience : amount;
        ATTACK_AMOUNT("%s took away %.0f experience points.");
        DEFENDER->experience -= amount;
        return;
    case 14:
        if (DEFENDER->holy_water <= 0) goto ordinary;
        print_game_message((char *)(char *)"Your holy water killed it!");
        --DEFENDER->holy_water;
        end_encounter();
        return;
    default:
        if (game_random() <= 0.2) {
            switch (ATTACKER->monster_type) {
            case 5:
                amount = floor(1.0 + game_random() * ((DEFENDER->level - 1.0) / 2.0));
                amount = DEFENDER->strength < amount ? DEFENDER->strength : amount;
                ATTACK_AMOUNT("%s sapped %0.f of your strength!");
                DEFENDER->strength -= amount;
                DEFENDER->battle_strength -= amount;
                break;
            case 6:
                if (DEFENDER->palantir) {
                    print_game_message((char *)(char *)"Wormtongue stole your palantir!");
                    DEFENDER->palantir = 0;
                } else if (game_random() > 0.5) {
                    ATTACK_MESSAGE("%s transformed your gems into gold!");
                    DEFENDER->gold = DEFENDER->gems + DEFENDER->gold;
                    DEFENDER->gems = 0.0;
                } else {
                    ATTACK_MESSAGE("%s scrambled your stats!");
                    scramble_stats();
                }
                break;
            case 7:
                ATTACK_MESSAGE("%s transported you!");
                move_current_player(0.0, 0.0, 3);
                show_surroundings();
                end_encounter();
                break;
            case 9:
                amount = floor(0.0 + game_random() * (DEFENDER->level * 7.5));
                amount = floor(amount) > DEFENDER->mana ? DEFENDER->mana : floor(amount);
                ATTACK_AMOUNT("%s sucked up %.0f of your mana!");
                DEFENDER->mana -= amount;
                break;
            case 10:
                if (DEFENDER->ring) {
                    print_game_message((char *)(char *)"The creature takes your ring...");
                    DEFENDER->ring = 0;
                    DEFENDER->ring_flag = 0;
                    end_encounter();
                } else {
                    ATTACK_MESSAGE("%s neutralized 1/5 of your brain!");
                    DEFENDER->brains *= 0.8;
                }
                break;
            case 11:
                ATTACK_MESSAGE("%s took half your gold and gems and flew off.");
                DEFENDER->gold /= 2.0;
                DEFENDER->gems /= 2.0;
                end_encounter();
                break;
            case 12:
                ATTACK_MESSAGE("%s stole one gold piece and ran away.");
                DEFENDER->gold = DEFENDER->gold - 1.0 < 0.0 ? 0.0 : DEFENDER->gold - 1.0;
                end_encounter();
                break;
            case 13:
                ATTACK_MESSAGE("%s has bitten and poisoned you!");
                DEFENDER->poison -= 1.0;
                break;
            case 15:
                ATTACK_MESSAGE("%s bit and poisoned you!");
                DEFENDER->poison += 0.25;
                break;
            case 17:
                ATTACK_MESSAGE("%s farted and scampered off.");
                DEFENDER->health /= 2.0;
                end_encounter();
                break;
            case 18:
                if (DEFENDER->ring) {
                    sprintf(message_buffer, "%s tried to steal your ring, ", DEFENDER->monster_name);
                    if (game_random() > 0.1)
                        print_game_message((char *)spr("%sbut was unsuccessful.", message_buffer));
                    else {
                        print_game_message((char *)spr("%sand ran away with it!", message_buffer));
                        DEFENDER->ring = 0;
                        end_encounter();
                    }
                }
                break;
            case 19:
                amount = floor(15.0 + game_random() * (DEFENDER->level * 10.0));
                amount = DEFENDER->health > amount ? amount : DEFENDER->health;
                ATTACK_AMOUNT("%s sapped %.0f of your energy.");
                DEFENDER->health -= amount;
                break;
            case 20:
                ATTACK_MESSAGE("%s took all your metal treasures!");
                DEFENDER->crowns = 0;
                DEFENDER->sword = DEFENDER->shield = DEFENDER->gold = 0.0;
                end_encounter();
                break;
            case 21:
                ATTACK_MESSAGE("%s poisoned you, and took one quik.");
                DEFENDER->poison += 5.0;
                DEFENDER->quick -= 1.0;
                break;
            case 22:
                ATTACK_MESSAGE("%s flew away.");
                end_encounter();
                break;
            case 24:
                ATTACK_MESSAGE("%s partially regenerated his energy.!");
                ATTACKER->health = floor((ATTACKER->original_health - ATTACKER->health) / 2.0) + ATTACKER->health;
                ATTACKER->strength = ATTACKER->original_strength;
                ATTACKER->damage = ATTACKER->spell_damage = 0.0;
                ATTACKER->max_speed = ATTACKER->last_speed;
                break;
            case 25:
                if (!DEFENDER->blind) {
                    ATTACK_MESSAGE("%s blinded you!");
                    DEFENDER->blind = 1;
                    strcpy(DEFENDER->monster_name, "A monster");
                }
                break;
            }
            return;
        }
    case 0:
    ordinary:
        amount = ORDINARY_ATTACK;
        break;
    }
    ATTACK_AMOUNT("%s hit you %.0f times!");
    if ((DEFENDER->battle_value -= amount) < 0.0) {
        DEFENDER->health = DEFENDER->battle_value + DEFENDER->health;
        DEFENDER->battle_value = 0.0;
    }
    if (DEFENDER->health <= 0.0) {
        end_encounter();
        character_death(DEFENDER->monster_name);
    }
}

/* 5:1202  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Clear this user's monster and restore the previous play state.
 */
void far _loadds end_encounter(void)
{
    current_monster = &active_monsters[usrnum];
    setmem(current_monster, 128, 0);
    change_play_state(-1);
}

/* 5:125A  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Apply a player hit, then resolve retaliation or the victory reward.
 */
void far _loadds damage_monster(double hits)
{
    current_monster = &active_monsters[usrnum];
    sprintf(message_buffer, "You hit %s %.0f times!", FIGHTER->monster_name, hits);
    print_game_message((char *)spr("%s", message_buffer));
    COMBAT->health -= hits;
    if (COMBAT->health > 0.0)
        monster_attack();
    else {
        if (COMBAT->monster_type == 23)
            print_game_message((char *)(char *)"You have defeated Morgoth, but he may return...");
        else {
            print_game_message((char *)spr("You killed it.  Good work, %s.", FIGHTER->name));
            if (COMBAT->monster_type == 3 && strcmp(COMBAT->name, "A Mimic") && !FIGHTER->blind)
                print_game_message((char *)(char *)"The body slowly changes into the form of a mimic.");
        }
        FIGHTER->experience += COMBAT->reward;
        if (game_random() < COMBAT->chance / 100.0)
            ++encounter_count;
        else if (FIGHTER->level > 1.0 && COMBAT->treasure > 0 &&
                 pow(0.4, encounter_count / 3 + FIGHTER->level / 3.0) + 0.2 < game_random())
            find_treasure();
        end_encounter();
        FIGHTER->combat_flag = 0;
    }
}

/* 5:14CD  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Copy a monster template and scale it for the character and encounter.
 */
void far _loadds prepare_monster(int monster)
{
    monster = monster < 99 ? monster : 99;
    active_monsters[usrnum] = monster_templates[monster];
    current_monster = &active_monsters[usrnum];
    if (MONSTER->monster_type == 2) {
        if (HUNTER->player_class < 2) {
            MONSTER->strength = (game_random() + 0.5) * MONSTER->strength;
            MONSTER->brains = (game_random() + 0.5) * MONSTER->brains;
            MONSTER->speed = (game_random() + 0.5) * MONSTER->speed;
            MONSTER->health = (game_random() + 0.5) * MONSTER->health;
            MONSTER->reward = (game_random() + 0.5) * MONSTER->reward;
            MONSTER->treasure = floor(0.0 + MONSTER->treasure * game_random());
        } else {
            strcpy(MONSTER->name, "Morgoth");
            MONSTER->strength = game_random() * (HUNTER->base_health + HUNTER->bonus_health) / 1.4
                              + game_random() * (HUNTER->base_health + HUNTER->bonus_health) / 1.5;
            MONSTER->brains = HUNTER->brains;
            MONSTER->health = HUNTER->strength * 30.0;
            MONSTER->monster_type = 23;
            MONSTER->speed = (HUNTER->player_class == 4) + HUNTER->speed * 1.1 ? HUNTER->speed : 0.0;
            MONSTER->chance = 0.0;
            MONSTER->treasure = 0;
            MONSTER->reward = 0.0;
        }
    } else if (MONSTER->monster_type == 3)
        copy_monster_name();
    if (MONSTER->monster_type != 23) {
        MONSTER->strength = (HUNTER->level / 2.0 + 1.0) * MONSTER->strength;
        MONSTER->brains = HUNTER->level * MONSTER->brains;
        MONSTER->speed = HUNTER->level * 1.0e-9 + MONSTER->speed;
        MONSTER->health = HUNTER->level * MONSTER->health;
        MONSTER->reward = HUNTER->level * MONSTER->reward;
    }
    if (HUNTER->blind)
        strcpy(HUNTER->monster_name, "A monster");
    else
        strcpy(HUNTER->monster_name, MONSTER->name);
    if (HUNTER->speed <= 0.0) {
        MONSTER->speed = -HUNTER->speed + MONSTER->speed;
        HUNTER->speed = 1.0;
    }
    MONSTER->original_strength = MONSTER->strength;
    MONSTER->last_speed = MONSTER->max_speed = MONSTER->speed;
    MONSTER->original_health = MONSTER->health;
    MONSTER->damage = MONSTER->spell_damage = 0.0;
}

/* 5:1A9F  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Copy a name from a randomly selected active monster record.
 * The source name remains a sprintf format string, as originally compiled (sic).
 */
void far _loadds copy_monster_name(void)
{
    int user;
    p04b_EW_SESSION *session;

    user = (int) floor(0.0 + game_random() * 100.0);
    session = &active_monsters[user];
    sprintf((char *)current_monster->bytes + 102,
            (char *)session->bytes + 102);
}

/* 5:1B16  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Roll the monster's treasure and apply the discovery to the character.
 */
void far _loadds find_treasure(void)
{
    int choice, duration;
    double type, gold, gems, amount;

    gold = 0.0;
    gems = 0.0;
    current_monster = &active_monsters[usrnum];
    choice = (int)floor(1.0 + game_random() * 3.0);
    type = LOOT->treasure;
    if (game_random() > 0.65) {
        if (LOOT->treasure > 7) {
            gems = floor(1.0 + game_random() *
                         (((type - 7.0) * (type - 7.0)) * (TREASURE->level - 1.0) / 4.0));
            sprintf(message_buffer, "You have discovered %.0f gems!", gems);
        } else {
            gold = floor(type * 10.0 + game_random() *
                         ((TREASURE->level - 1.0) * (type * type * 10.0)));
            sprintf(message_buffer, "You have found %.0f gold pieces.", gold);
        }
        print_game_message((char *)spr("%s", message_buffer));
        if (game_random() < type / 35.0 + 0.04) {
            prf("They were cursed! ");
            survive_curse();
        } else
            award_treasure(gold, gems);
        return;
    }
    prf("You have found some treasure. ");
    if (game_random() < 0.08 && LOOT->treasure != 4) {
        prf("It was cursed! ");
        survive_curse();
        return;
    }
    switch (LOOT->treasure) {
    case 1:
        switch (choice) {
        case 1:
            prf("You've discovered a power booster!\r");
            TREASURE->mana += floor(TREASURE->level * 4.0 + game_random() * (TREASURE->level * 30.0));
            break;
        case 2:
            prf("You have encountered a druid.\r");
            TREASURE->experience += floor(0.0 + game_random() * (TREASURE->level * 400.0 + 2000.0));
            break;
        case 3:
            prf("You have found a holy orb.\r");
            TREASURE->sin = TREASURE->sin - 0.25 < 0.0 ? 0.0 : TREASURE->sin - 0.25;
            break;
        }
        break;
    case 2:
        switch (choice) {
        case 1: prf("You have found an amulet.\r"); ++TREASURE->amulets; break;
        case 2: prf("You've found some holy water!\r"); ++TREASURE->holy_water; break;
        case 3:
            prf("You've met a hermit!\r");
            TREASURE->sin *= 0.75;
            TREASURE->mana += TREASURE->level * 12.0;
            break;
        }
        break;
    case 3:
        switch (choice) {
        case 1:
            amount = floor(7.0 + game_random() * (TREASURE->level / 10.0 + 30.0));
            sprintf(message_buffer, "You've found a +%.0f shield!\r", amount);
            printf("%s\r", message_buffer);
            if (TREASURE->shield <= amount) TREASURE->shield = amount;
            else prf(already_better_text);
            break;
        case 2: prf("You have rescued a virgin.\r"); TREASURE->virgin = 1; break;
        case 3: prf("You've found a potion of cure poison and quaff it down.\r"); TREASURE->poison -= 1.0; break;
        }
        break;
    case 4:
        prf("You've found a scroll. ");
        switch ((int)floor(1.0 + game_random() * 6.0)) {
        case 1:
            prf("It throws up a shield for your next monster.\r");
            TREASURE->battle_value = (TREASURE->base_health + TREASURE->health) * 5.5 + TREASURE->level * 50.0;
            break;
        case 2: prf("It makes you invisible for you next monster.\r"); TREASURE->speed = 1000000.0; break;
        case 3: prf("It increases your strength ten fold to fight your next monster.\r"); TREASURE->strength *= 10.0; break;
        case 4:
            prf("It is a general knowledge scroll.\r");
            TREASURE->brains += floor(2.0 + game_random() * TREASURE->level);
            TREASURE->magic += floor(1.0 + game_random() * (TREASURE->level / 2.0));
            break;
        case 5: break;
        case 6: prf("It was cursed! "); survive_curse(); break;
        }
        break;
    case 5:
        switch (choice) {
        case 1:
            amount = floor(TREASURE->level / 4.0 + 5.0 + game_random() * (TREASURE->level / 2.0 + 9.0));
            sprintf(message_buffer, "You've discovered a +%.0f dagger.\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->sword <= amount) TREASURE->sword = amount;
            else prf(already_better_text);
            break;
        case 2:
            amount = floor(TREASURE->level * 3.0 + 7.5 + game_random() * (TREASURE->level * 2.0 + 160.0));
            sprintf(message_buffer, "You have found some +%.0f armour!\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->shield <= amount) TREASURE->shield = amount;
            else prf(already_better_text);
            break;
        case 3: prf("You've found a tablet.\r"); TREASURE->brains += TREASURE->level * 4.5; break;
        }
        break;
    case 6:
        switch (choice) {
        case 1:
            prf("You've found a priest.\r");
            TREASURE->health = TREASURE->base_health + TREASURE->shield;
            TREASURE->sin /= 2.0;
            TREASURE->mana += TREASURE->level * 24.0;
            TREASURE->brains += TREASURE->level;
            break;
        case 2:
            prf("You have come upon Robin Hood!\r");
            TREASURE->shield += TREASURE->level * 2.0;
            TREASURE->sword_bonus += TREASURE->level / 2.5 + 1.0;
            break;
        case 3:
            amount = floor(TREASURE->level / 4.0 + 2.0 + game_random() * (TREASURE->level / 1.2 + 10.0));
            sprintf(message_buffer, "You have found a +%.0f axe!\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->sword <= amount) TREASURE->sword = amount;
            else prf(already_better_text);
            break;
        }
        break;
    case 7:
        switch (choice) {
        case 1: prf("You've discovered a charm!\r"); ++TREASURE->charms; break;
        case 2:
            prf("You have encountered Merlyn!\r");
            TREASURE->brains += TREASURE->level + 5.0;
            TREASURE->magic += TREASURE->level / 3.0 + 5.0;
            TREASURE->mana += TREASURE->level * 10.0;
            break;
        case 3:
            amount = floor(TREASURE->level / 3.0 + 5.0 + game_random() * (TREASURE->level / 1.5 + 20.0));
            sprintf(message_buffer, "You have found a +%.0f war hammer!\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->sword <= amount) TREASURE->sword = amount;
            else prf(already_better_text);
            break;
        }
        break;
    case 8:
        switch (choice) {
        case 1:
            prf("You have found a healing potion.\r");
            TREASURE->poison = TREASURE->poison - 2.0 > -2.0 ? -2.0 : TREASURE->poison - 2.0;
            break;
        case 2:
            prf("You have discovered a transporter.");
            move_current_player(TREASURE->x, TREASURE->y, 2);
            show_surroundings();
            break;
        case 3:
            amount = floor(TREASURE->level / 1.2 + 10.0 + game_random() * (TREASURE->level * 3.0 + 30.0));
            sprintf(message_buffer, "You've found a +%.0f sword!\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->sword <= amount) TREASURE->sword = amount;
            else prf(already_better_text);
            break;
        }
        break;
    case 10: case 11: case 12: case 13:
        if (game_random() < 0.33) {
            if (LOOT->treasure == 10) {
                prf("You've found a pair of elven boots!\r"); TREASURE->boots += 2.0; break;
            }
            if (LOOT->treasure == 11 && !TREASURE->palantir) {
                prf("You've acquired Saruman's palantir.\r"); TREASURE->palantir = 1; break;
            }
            if (!TREASURE->ring && TREASURE->player_class < 2 &&
                (LOOT->treasure == 12 || LOOT->treasure == 13)) {
                if (game_random() < 0.8) {
                    if (LOOT->treasure == 12) { choice = 1; duration = 35; }
                    else { choice = 2; duration = 0; }
                } else {
                    choice = 3;
                    duration = race_templates[TREASURE->race].ring_duration +
                               (int)floor(0.0 + game_random() * 5.0) + 15;
                }
                prf("You've discovered a ring.");
                TREASURE->ring = choice;
                TREASURE->ring_duration = duration;
                break;
            }
        }
        /* Fall through to the ordinary high-tier rewards. */
    case 9:
        switch (choice) {
        case 1:
            if (TREASURE->rank <= 1000.0 && TREASURE->crowns <= 3 && TREASURE->rank >= 10.0) {
                prf("You have found a golden crown!\r"); ++TREASURE->crowns; break;
            }
            /* Fall through: ineligible crown becomes a blessing. */
        case 2:
            prf("You've been blessed!\r");
            TREASURE->blessed = 1;
            TREASURE->sin /= 3.0;
            TREASURE->health = TREASURE->base_health + TREASURE->shield;
            TREASURE->mana += TREASURE->level * 100.0;
            break;
        case 3:
            amount = floor(1.0 + game_random() * (TREASURE->level / 5.0 + 5.0));
            amount = amount < 99.0 ? amount : 99.0;
            sprintf(message_buffer, "You have discovered some +%.0f quicksilver!\r", amount);
            prf("%s\r", message_buffer);
            if (TREASURE->quicksilver <= amount) TREASURE->quicksilver = amount;
            else prf(already_better_text);
            break;
        }
        break;
    }
}

/* 5:2C8C  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Consume a charm or amulet, otherwise weaken and poison the character.
 */
void far _loadds survive_curse(void)
{
    if (current_player->charms > 0) {
        prf("But your charm saved you!\r");
        --current_player->charms;
    } else if (current_player->amulets > 0) {
        prf("But your amulet saved you!\r");
        --current_player->amulets;
    } else {
        current_player->current_health =
            (current_player->base_health + current_player->bonus_health)
            / 10.0;
        current_player->recovery += 0.25;
        prf("\r");
    }
}

/* 5:2D5A  (part04[PART04_SEG5=1,__BORLANDC__=1024]) */
/*
 * Exchange two randomly chosen character attributes.
 */
void far _loadds scramble_stats(void)
{
    double first, second;
    double *p;
    double values[6];
    int i, j;

    p = values;
    *p++ = current_player->strength;
    *p++ = current_player->mana;
    *p++ = current_player->brains;
    *p++ = current_player->magic;
    *p++ = current_player->current_health;
    *p = current_player->sin;
    i = (int) floor(0.0 + game_random() * 5.0);
    j = (int) floor(0.0 + game_random() * 5.0);
    p = values;
    first = p[i];
    second = p[j];
    p[i] = second;
    p[j] = first;
    current_player->strength = *p++;
    current_player->mana = *p++;
    current_player->brains = *p++;
    current_player->magic = *p++;
    current_player->current_health = *p++;
    current_player->sin = *p;
}

/* data segment 11, offset 0000 */
int near encounter_count = 1;

typedef char assert_e5_mon_size[sizeof(p04b_EW_SESSION) == 128 ? 1 : -1];
