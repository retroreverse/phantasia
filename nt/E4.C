/* E4.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* ---- part03[__BORLANDC__=1024]: types and declarations ---- */







typedef struct p03a_ew_player {
    char account /* +0x00 */[30];
    char name /* +0x1E */[21];
    unsigned long flags /* +0x33 */;
    double experience /* +0x37 */;
    double level /* +0x3F */;
    double strength /* +0x47 */;
    double sword /* +0x4F */;
    double might /* +0x57 */;
    double energy /* +0x5F */;
    double max_energy /* +0x67 */;
    double shield /* +0x6F */;
    double quickness /* +0x77 */;
    double quicksilver /* +0x7F */;
    double speed /* +0x87 */;
    double magic /* +0x8F */;
    double mana /* +0x97 */;
    double brains /* +0x9F */;
    double poison /* +0xA7 */;
    double gold /* +0xAF */;
    double gems /* +0xB7 */;
    double sin /* +0xBF */;
    double x /* +0xC7 */;
    double y /* +0xCF */;
    double bestowed_gold /* +0xD7 */;
    double unused_stat /* +0xDF */;
    short ring /* +0xE7 */;
    short ring_left /* +0xE9 */;
    short ring_in_use /* +0xEB */;
    unsigned long age /* +0xED */;
    short age_bracket /* +0xF1 */;
    unsigned char rank /* +0xF3 */;
    short privilege /* +0xF4 */;
    short extra_lives /* +0xF6 */;
    short crowns /* +0xF8 */;
    short charms /* +0xFA */;
    short amulets /* +0xFC */;
    short holy_water /* +0xFE */;
    short idle /* +0x100 */;
    short state /* +0x102 */;
    short saved_state /* +0x104 */;
    short command /* +0x106 */;
    short unused_counter /* +0x108 */;
    short palantir /* +0x10A */;
    short blessing /* +0x10C */;
    short virgin /* +0x10E */;
    short blind /* +0x110 */;
    double circle /* +0x112 */;
    char reserved_011a /* +0x11A */[8];
    short at_throne /* +0x122 */, beyond_no_return /* +0x124 */, in_dead_marshes /* +0x126 */;
    char reserved_0128 /* +0x128 */[400-296];
} p03a_EW_PLAYER;









































double far _loadds game_random(void);
double far _loadds world_distance(double, double, double, double);
void far _loadds command_status(void);
int far _loadds find_active_player(char *name);
void far _loadds command_heal(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
void far _loadds broadcast_world(void);
double far _loadds game_random(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);
double far _loadds experience_level(double value);
void far _loadds broadcast_here(void);
void far _loadds command_bestow(void);
void far _loadds command_seek(void);
void far _loadds command_bestow(void);
void far _loadds command_heal(void);
int far _loadds find_active_player(char *name);
void far _loadds command_status(void);
void far _loadds command_seek(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
double far _loadds game_random(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);
double far _loadds experience_level(double value);
void far _loadds broadcast_here(void);
void far _loadds broadcast_world(void);







void far _loadds command_bestow(void);
void far _loadds command_heal(void);
int far _loadds find_active_player(char *name);
void far _loadds command_status(void);
void far _loadds command_seek(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
double far _loadds game_random(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);
double far _loadds experience_level(double value);
void far _loadds broadcast_here(void);
void far _loadds broadcast_world(void);
void far _loadds show_status_panel(void);

















typedef struct p03a_ew_class {
    double brains_per_level /* +0x00 */, mana_per_level /* +0x08 */, poison_factor /* +0x10 */, carrying_capacity /* +0x18 */;
    char reserved_0020 /* +0x20 */[0x4a-0x20]; double strength_growth /* +0x4A */;
    char reserved_0052 /* +0x52 */[0x62-0x52]; double mana_growth /* +0x62 */;
    char reserved_006a /* +0x6A */[0x7a-0x6a]; double energy_growth /* +0x7A */;
    char reserved_0082 /* +0x82 */[0x92-0x82]; double brains_growth /* +0x92 */;
    char reserved_009a /* +0x9A */[0xaa-0x9a]; double magic_growth /* +0xAA */;
} p03a_EW_CLASS;

extern void far _loadds character_death(char *);




void far _loadds command_bestow(void);
void far _loadds command_heal(void);
int far _loadds find_active_player(char *name);
void far _loadds command_status(void);
void far _loadds command_seek(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
double far _loadds game_random(void);
void far _loadds show_status_panel(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);
double far _loadds experience_level(double value);
void far _loadds broadcast_here(void);
void far _loadds broadcast_world(void);
void far _loadds show_character_stats(void);
void far _loadds advance_level(void);













typedef int near ew_region_messages__p03a[][4];
typedef char *near ew_region_names__p03a[][4];
void far _loadds command_bestow(void);
void far _loadds command_heal(void);
int far _loadds find_active_player(char *name);
void far _loadds command_status(void);
void far _loadds command_seek(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
double far _loadds game_random(void);
void far _loadds show_status_panel(void);
void far _loadds show_character_stats(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);
void far _loadds advance_level(void);
double far _loadds experience_level(double value);
void far _loadds broadcast_here(void);
void far _loadds broadcast_world(void);
void far _loadds command_bestow(void);
void far _loadds command_heal(void);
int far _loadds find_active_player(char *name);
void far _loadds command_status(void);
void far _loadds command_seek(void);
void far _loadds command_transport(void);
void far _loadds command_curse(void);
void far _loadds command_bless(void);
double far _loadds game_random(void);
void far _loadds move_current_player(double x, double y, int mode);
void far _loadds show_status_panel(void);
void far _loadds show_character_stats(void);
double far _loadds world_distance(double x1, double x2, double y1, double y2);

void far _loadds update_character(void);
void far _loadds advance_level(void);
double far _loadds experience_level(double value);











void far _loadds character_death(char *reason);
void far _loadds broadcast_here(void);
void far _loadds broadcast_world(void);
/* addresses first named by part03[__BORLANDC__=1024]: declared with its types */
extern p03a_EW_CLASS far race_templates[];
extern char far message_buffer[];
extern p03a_EW_PLAYER * far scan_player;
extern p03a_EW_PLAYER * far game_players;
extern p03a_EW_PLAYER * far current_player;
extern char *near death_messages[];
extern char *near character_titles[];
extern int near region_messages[4][4];

/* ---- part04[__BORLANDC__=1024]: types and declarations ---- */






typedef struct p04a_ew_player_state {
    unsigned char preceding_fields /* +0x00 */[258];
    short state /* +0x102 */;
    short saved_state /* +0x104 */;
} p04a_EW_PLAYER_STATE;
typedef p04a_EW_PLAYER_STATE * far ew_current_player__p04a;
void far _loadds change_play_state(int state);


void far _loadds show_command_help(void);
void far _loadds enter_trading_post(void);

extern void far update_high_score(void);
void far _loadds save_character(void);
typedef struct p04a_ew_rest_player {
    char prefix /* +0x00 */[63];
    double level /* +0x3F */;
    char gap47 /* +0x47 */[24];
    double health /* +0x5F */, base_health /* +0x67 */, bonus_health /* +0x6F */;
    char gap77 /* +0x77 */[32];
    double energy /* +0x97 */;
    char gap9f /* +0x9F */[99];
    short state /* +0x102 */;
    char gap104 /* +0x104 */[14];
    double experience /* +0x112 */;
    char gap11a /* +0x11A */[8];
    short flag /* +0x122 */;
} p04a_EW_REST_PLAYER;

void far _loadds recover_character(int mode);
typedef struct p04a_ew_score {
    char name /* +0x00 */[30];
    double level /* +0x1E */;
    char type /* +0x26 */[20];
    char description /* +0x3A */[42];
} p04a_EW_SCORE;


typedef char near ew_score_first__p04a[];


typedef char near ew_line_format__p04a[];

void far _loadds show_high_scores(void);
typedef struct p04a_ew_score_player {
    char name /* +0x00 */[30];
    char description /* +0x1E */[20];
    char gap32 /* +0x32 */[13];
    double level /* +0x3F */;
} p04a_EW_SCORE_PLAYER;
void far _loadds update_high_score(void);
typedef struct p04a_ew_king_player {
    char name /* +0x00 */[30];
    char description /* +0x1E */[20];
    char gap32 /* +0x32 */[194];
    short player_class /* +0xF4 */;
    short gapf6 /* +0xF6 */;
    short counter /* +0xF8 */;
    char gapfa /* +0xFA */[8];
    short state /* +0x102 */;
    char rest /* +0x104 */[140];
} p04a_EW_KING_PLAYER;









extern void far _loadds show_surroundings(void);
void far _loadds claim_throne(void);

typedef struct p04a_ew_visible_player {
    char name /* +0x00 */[30];
    char description /* +0x1E */[21];
    long flags /* +0x33 */;
    char gap37 /* +0x37 */[8];
    double level /* +0x3F */;
    char gap47 /* +0x47 */[128];
    double x /* +0xC7 */, y /* +0xCF */;
    char gapd7 /* +0xD7 */[29];
    short player_class /* +0xF4 */;
    char gapf6 /* +0xF6 */[12];
    short state /* +0x102 */;
    char gap104 /* +0x104 */[6];
    short vision /* +0x10A */;
    char gap10c /* +0x10C */[4];
    short blind /* +0x110 */;
    char suffix /* +0x112 */[126];
} p04a_EW_VISIBLE_PLAYER;
typedef p04a_EW_VISIBLE_PLAYER * far ew_scan_player__p04a;
typedef p04a_EW_VISIBLE_PLAYER * far ew_players__p04a;









void far _loadds list_players(void);
typedef struct p04a_ew_money_player {
    char prefix /* +0x00 */[175];
    double gold /* +0xAF */, gems /* +0xB7 */;
} p04a_EW_MONEY_PLAYER;


extern void far _loadds award_treasure(double, double);

typedef struct p04a_ew_event_player {
    char p0 /* +0x00 */[55];
    double experience /* +0x37 */;
    char p3f /* +0x3F */[32];
    double health /* +0x5F */, base_health /* +0x67 */, bonus_health /* +0x6F */;
    char p77 /* +0x77 */[32];
    double brains /* +0x97 */;
    char p9f /* +0x9F */[8];
    double poison /* +0xA7 */, gold /* +0xAF */;
    char pb7 /* +0xB7 */[8];
    double sin /* +0xBF */;
    char pc7 /* +0xC7 */[44];
    unsigned char race /* +0xF3 */;
    char pf4 /* +0xF4 */[8];
    short amulets /* +0xFC */, holy_water /* +0xFE */;
    char p100 /* +0x100 */[16];
    short blind /* +0x110 */;
} p04a_EW_EVENT_PLAYER;
typedef struct p04a_ew_race_record {
    char p0 /* +0x00 */[16];
    double poison_factor /* +0x10 */;
    char p18 /* +0x18 */[154];
} p04a_EW_RACE_RECORD;
typedef p04a_EW_RACE_RECORD far ew_races__p04a[];
















void far _loadds random_world_event(void);
void far _loadds award_treasure(double gold, double gems);
void far _loadds show_surroundings(void);
/* addresses first named by part04[__BORLANDC__=1024]: declared with its types */
extern int far help_message;
extern void * far high_scores_database;
extern void * far players_database;
extern FILE * far void_file;
extern char far grail_location[];

/* 4:0000  (part03[__BORLANDC__=1024]) */
/*
 * Clear a new character's statistics and roll its gold and starting position.
 */
void far _loadds init_character(void *player_v)
{
    p03a_EW_PLAYER *player = (p03a_EW_PLAYER *)player_v;
    player->experience = player->level = player->strength = player->sword =
    player->might = player->energy = player->max_energy = player->shield =
    player->quickness = player->quicksilver = player->speed = player->magic =
    player->mana = player->brains = player->poison = player->gems =
    player->sin = player->bestowed_gold = player->unused_stat = 0.0;
    player->gold = floor(game_random() * 75.0 + 50.0) + 0.1;
    player->x = floor(game_random() * 251.0 + -125.0);
    player->y = floor(game_random() * 251.0 + -125.0);
    player->ring = 0;
    player->ring_left = 0;
    player->ring_in_use = 0;
    player->age = 0L;
    player->age_bracket = 1;
    player->rank = 1;
    player->privilege = 0;
    player->extra_lives = player->crowns = player->charms = player->amulets =
    player->holy_water = player->idle = 0;
    player->state = 0;
    player->command = 0;
    player->unused_counter = 0;
    player->palantir = player->blessing = player->virgin = player->blind = 0;
    player->name[0] = player->account[0] = 0;
}

/* 4:022D  (part03[__BORLANDC__=1024]) */
/*
 * Return the next game roll as a fraction below one.
 */
double far _loadds game_random(void)
{
    return rand() / 32768.0;
}

/* 4:024B  (part03[__BORLANDC__=1024]) */
/*
 * Draw the location, energy, mana, strength and current status.
 */
void far _loadds show_status_panel(void)
{
    prf("\033[1H");
    describe_location(current_player, 1);
    sprintf(message_buffer, "%sLevel :%s%7.0f   %sEnergy  :%s%9.0f%s(%s%9.0f%s)  %sMana :%s%9.0f  %sStatus:",
        "\033[1;36m", "\033[1;33m", current_player->level,
        "\033[1;36m", "\033[1;33m", current_player->energy,
        "\033[1;37m", "\033[1;33m", current_player->max_energy + current_player->shield,
        "\033[1;37m", "\033[1;36m", "\033[1;33m", current_player->mana,
        "\033[1;36m");
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sQuick :%s%3.0f%s(%s%3.0f%s)  %sStrength:%s%9.0f%s(%s%9.0f%s)  %sGold :%s%9.0f  %s%-20s",
        "\033[1;36m", "\033[1;33m", current_player->speed,
        "\033[1;37m", "\033[1;33m", current_player->quickness + current_player->quicksilver,
        "\033[1;37m", "\033[1;36m", "\033[1;33m", current_player->might,
        "\033[1;37m", "\033[1;33m", current_player->strength + current_player->sword,
        "\033[1;37m", "\033[1;36m", "\033[1;33m", current_player->gold,
        "\033[1;36m", character_status(current_player));
    prf("%s\r", message_buffer);
}

/* 4:0441  (part03[__BORLANDC__=1024]) */
/*
 * Print the character's attributes, possessions and blessings.
 */
void far _loadds show_character_stats(void)
{
    char *truth[] = {"False", " True"};
    prf("%sType: %s%s\r", "\033[1;36m", "\033[1;37m",
           character_title(current_player, 0));
    sprintf(message_buffer, "%sExperience: %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->experience);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sHoly Water: %s%9d", "\033[1;36m", "\033[1;33m", current_player->holy_water);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sBrains    : %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->brains);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sAmulets   : %s%9d", "\033[1;36m", "\033[1;33m", current_player->amulets);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sMagic Lvl : %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->magic);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sCharms    : %s%9d", "\033[1;36m", "\033[1;33m", current_player->charms);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sSin       : %s%9.5f", "\033[1;36m", "\033[1;33m", current_player->sin);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sCrowns    : %s%9d", "\033[1;36m", "\033[1;33m", current_player->crowns);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sPoison    : %s%9.5f", "\033[1;36m", "\033[1;33m", current_player->poison);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sShield    : %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->shield);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sGems      : %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->gems);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sSword     : %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->sword);
    prf("%s\r", message_buffer);
    sprintf(message_buffer, "%sAge       : %s%9d", "\033[1;36m", "\033[1;33m", current_player->age);
    prf("%-40s", message_buffer);
    sprintf(message_buffer, "%sQuickslver: %s%9.0f", "\033[1;36m", "\033[1;33m", current_player->quicksilver);
    prf("%s\r", message_buffer);
    prf("\r%sBlessing: %s%s   %sRing: %s%s   %sVirgin: %s%s   %sPalantir: %s%s\r",
        "\033[1;36m", "\033[1;37m", truth[current_player->blessing],
        "\033[1;36m", "\033[1;37m", truth[current_player->ring != 0],
        "\033[1;36m", "\033[1;37m", truth[current_player->virgin],
        "\033[1;36m", "\033[1;37m", truth[current_player->palantir]);
}

/* 4:08D3  (part03[__BORLANDC__=1024]) */
/*
 * Choose the short description of a character's current state.
 */
char * far _loadds character_status(void *player_v)
{
    p03a_EW_PLAYER *player = (p03a_EW_PLAYER *)player_v;
    switch (player->state) {
    case 2:
        if ((player->max_energy + player->shield) * 0.2 > player->energy)
            return "Low Energy";
        if (player->blind) return "Blind";
        return "In game";
    case 3: return "Cloaked";
    case 4: return "In Battle";
    case 5: return "Encounter";
    case 6: return "Trading";
    case 1: return "Off";
    case 7: return "Hung up";
    default: return "";
    }
}

/* 4:097B  (part03[__BORLANDC__=1024]) */
/*
 * Move the current character and update its circle and location flags.
 */
void far _loadds move_current_player(double x, double y, int mode)
{
    switch (mode) {
    case 2:
        x = current_player->x + floor(game_random() * 5.0 + 1.0);
        y = current_player->y - floor(game_random() * 5.0 + 1.0);
    case 0:
        if (current_player->beyond_no_return && fabs(x) < 1100000.0 && fabs(y) < 1100000.0) {
            if (fabs(x) > fabs(y))
                x = (fabs(current_player->x) > 1100000.0 ? fabs(current_player->x) : 1100000.0) * (current_player->x < 0.0 ? -1 : 1);
            else
                y = (fabs(current_player->y) > 1100000.0 ? fabs(current_player->y) : 1100000.0) * (current_player->y < 0.0 ? -1 : 1);
        }
        break;
    case 3:
        x = current_player->x + floor(game_random() * (current_player->circle * 250.0) + current_player->circle * 50.0) * (current_player->x < 0.0 ? -1 : 1);
        y = current_player->y + floor(game_random() * (current_player->circle * 250.0) + current_player->circle * 50.0) * (current_player->y < 0.0 ? -1 : 1);
        break;
    }
    current_player->circle = floor(world_distance(current_player->x = floor(x), 0.0, current_player->y = floor(y), 0.0) / 125.0 + 1.0);
    current_player->at_throne = current_player->in_dead_marshes = current_player->beyond_no_return = 0;
    if (current_player->x == 0.0 && current_player->y == 0.0)
        current_player->at_throne = 1;
    else if (current_player->circle < 35.0 && current_player->circle >= 20.0)
        current_player->in_dead_marshes = 1;
    else if ((fabs(current_player->x) > fabs(current_player->y) ? fabs(current_player->x) : fabs(current_player->y)) >= 1100000.0)
        current_player->beyond_no_return = 1;
}

/* 4:0F60  (part03[__BORLANDC__=1024]) */
/*
 * Move a specified character and update its circle and location flags.
 */
void far _loadds move_player(void *player_v, double x, double y, int mode)
{
    p03a_EW_PLAYER *player = (p03a_EW_PLAYER *)player_v;
    switch (mode) {
    case 2:
        x = player->x + floor(game_random() * 5.0 + 1.0);
        y = player->y - floor(game_random() * 5.0 + 1.0);
    case 0:
        if (player->beyond_no_return && fabs(x) < 1100000.0 && fabs(y) < 1100000.0) {
            if (fabs(x) > fabs(y))
                x = (fabs(player->x) > 1100000.0 ? fabs(player->x) : 1100000.0) * (player->x < 0.0 ? -1 : 1);
            else
                y = (fabs(player->y) > 1100000.0 ? fabs(player->y) : 1100000.0) * (player->y < 0.0 ? -1 : 1);
        }
        break;
    case 3:
        x = player->x + floor(game_random() * (player->circle * 250.0) + player->circle * 50.0) * (player->x < 0.0 ? -1 : 1);
        y = player->y + floor(game_random() * (player->circle * 250.0) + player->circle * 50.0) * (player->y < 0.0 ? -1 : 1);
        break;
    }
    player->circle = floor(world_distance(player->x = floor(x), 0.0, player->y = floor(y), 0.0) / 125.0 + 1.0);
    player->at_throne = player->in_dead_marshes = player->beyond_no_return = 0;
    if (player->x == 0.0 && player->y == 0.0)
        player->at_throne = 1;
    else if (player->circle < 35.0 && player->circle >= 20.0)
        player->in_dead_marshes = 1;
    else if ((fabs(player->x) > fabs(player->y) ? fabs(player->x) : fabs(player->y)) >= 1100000.0)
        player->beyond_no_return = 1;
}

/* 4:1457  (part03[__BORLANDC__=1024]) */
/*
 * Measure the straight-line distance between two world coordinates.
 */
double far _loadds world_distance(double x1, double x2, double y1, double y2)
{
    double x, y;
    x = x1 - x2;
    y = y1 - y2;
    return sqrt(x*x + y*y);
}

/* 4:14A0  (part03[__BORLANDC__=1024]) */
/*
 * Apply level gains, burdens, poison, rings and age to the character.
 */
void far _loadds update_character(void)
{
    double amount;
    if (experience_level(current_player->experience) > current_player->level)
        advance_level();
    if (current_player->privilege == 3)
        current_player->circle = current_player->level / 5.0;
    amount = (current_player->gold + current_player->gems / 2.0 - 1000.0) / race_templates[current_player->rank].carrying_capacity - current_player->level;
    amount = 0.0 > amount ? 0.0 : amount;
    current_player->speed = current_player->quickness + current_player->quicksilver - amount;
    if (current_player->poison > 0.0) {
        amount = 1.0 - race_templates[current_player->rank].poison_factor * current_player->poison / 800.0;
        amount = 0.1 > amount ? 0.1 : amount;
    } else
        amount = 1.0;
    current_player->might = current_player->strength * amount + current_player->sword;
    current_player->quicksilver = current_player->quicksilver > 99.0 ? 99.0 : current_player->quicksilver;
    current_player->mana = race_templates[current_player->rank].mana_per_level * current_player->level + 1000.0 > current_player->mana ? current_player->mana : race_templates[current_player->rank].mana_per_level * current_player->level + 1000.0;
    current_player->brains = race_templates[current_player->rank].brains_per_level * current_player->level + 200.0 > current_player->brains ? current_player->brains : race_templates[current_player->rank].brains_per_level * current_player->level + 200.0;
    current_player->charms = current_player->charms < current_player->level + 10.0 ? current_player->charms : current_player->level + 10.0;
    current_player->gold = floor(current_player->gold) + 0.1;
    current_player->gems = floor(current_player->gems) + 0.1;
    current_player->mana = floor(current_player->mana) + 0.1;
    if (current_player->ring) {
        current_player->energy = current_player->max_energy + current_player->shield;
        if (current_player->ring_left <= 0) {
            switch (current_player->ring) {
            case 3:
                current_player->ring = 4;
                current_player->ring_left = floor(game_random() * 25.0 + 10.0);
                break;
            case 1: current_player->ring = 0; break;
            case 4: character_death("A cursed ring"); break;
            case 2: current_player->ring_left = 0; break;
            }
        }
    }
    if ((long)current_player->age / 500L > current_player->age_bracket) {
        ++current_player->age_bracket;
        if (current_player->quickness > 23.0) current_player->quickness *= 0.99;
        current_player->strength *= 0.97;
        current_player->brains *= 0.95;
        current_player->magic *= 0.97;
        current_player->max_energy *= 0.95;
        current_player->quicksilver *= 0.95;
        current_player->sword *= 0.93;
        current_player->shield *= 0.93;
    }
}

/* 4:1BFA  (part03[__BORLANDC__=1024]) */
/*
 * Award the race's attribute gains and handle rank milestones.
 */
void far _loadds advance_level(void)
{
    p03a_EW_CLASS *kind = &race_templates[current_player->rank == 5
        ? (int)floor(game_random() * 5.0 + 0.0) : current_player->rank];
    double level = experience_level(current_player->experience);
    double increase = level - current_player->level;
    current_player->level = level;
    outprf(usrnum);
    clrprf();
    sprintf(message_buffer, "Welcome to level %.0f!", current_player->level);
    print_game_message((char *)spr("\007%s", message_buffer));
    current_player->strength += kind->strength_growth * increase;
    current_player->mana += kind->mana_growth * increase;
    current_player->brains += kind->brains_growth * increase;
    current_player->magic += kind->magic_growth * increase;
    current_player->max_energy += kind->energy_growth * increase;
    current_player->energy = current_player->max_energy + current_player->shield;
    if (current_player->crowns > 0 && current_player->level >= 1000.0) {
        current_player->gold += current_player->crowns * 5000.0;
        current_player->crowns = 0;
    }
    if (current_player->level >= 3000.0 && current_player->privilege < 2) {
        print_game_message((char *)"You have made it to the Council of the Wise. Good Luck on your search for the Holy Grail.");
        current_player->privilege = 2;
        current_player->ring = 0;
        current_player->ring_left = 0;
        current_player->extra_lives = 3;
    }
    save_character();
    if (current_player->level > 9999.0 && current_player->privilege != 3)
        character_death("Old age");
}

/* 4:1F67  (part03[__BORLANDC__=1024]) */
/*
 * Convert accumulated experience into a whole character level.
 */
double far _loadds experience_level(double value)
{
    if (value < 11000000.0)
        return floor(pow(value / 1000.0, 0.4875));
    else
        return floor(pow(value / 1250.0, 0.4865));
}

/* data segment 10, offset 0008 */
char *near death_messages[] = {
  (void far *)"You have been wounded beyond repair.", (void far *)"You have been disemboweled.", (void far *)"You've been mashed, mauled, and spit upon.  (You're dead.)", (void far *)"You died!", (void far *)"You're a complete failure -- you've died!!", (void far *)"You have been dealt a fatal blow!"
};

/* 4:1FD7  (part03[__BORLANDC__=1024]) */
/*
 * Apply death protections or record the character's final death.
 */
void far _loadds character_death(char *reason)
{
    FILE *file;
    if (strcmp(reason, "Suicide")) {
        if (current_player->level > 9999.0)
            print_game_message((char *)"Characters must be retired upon reaching level 10000.  Sorry.");
        else if (current_player->extra_lives > 0) {
            print_game_message((char *)"You should be more cautious.  You've been killed.");
            print_game_message((char *)spr("You only have %d more chance(s).\r", --current_player->extra_lives));
            current_player->energy = current_player->max_energy;
            return;
        } else if (current_player->privilege == 3) {
            print_game_message((char *)"You had your chances, but Valar aren't totally immortal. You are now left to wither and die." "..");
            current_player->brains = current_player->level / 25.0;
            current_player->energy = current_player->max_energy /= 5.0;
            current_player->quicksilver = current_player->sword = 0.0;
            current_player->privilege = 2;
            return;
        } else if (current_player->ring_in_use && (current_player->ring == 2 || current_player->ring == 1)) {
            print_game_message((char *)"Your ring saved you from death!");
            current_player->ring = 0;
            current_player->energy = current_player->max_energy / 12.0 + 1.0;
            if (current_player->crowns > 0) --current_player->crowns;
            return;
        } else if (current_player->level > 10.0) {
            prfmsg(77, current_player->name);
            if (current_player->sin > 10.0) {
                prfmsg(79);
                outprf(usrnum);
                clrprf();
            } else {
                prfmsg(78);
                outprf(usrnum);
                clrprf();
                end_encounter();
                current_player->experience = floor(current_player->experience / 2.0);
                current_player->level = experience_level(current_player->experience);
                current_player->energy = current_player->max_energy;
                return;
            }
        }
    }
    file = fopen("lastdead", "w");
    fprintf(file, "%s run by %s killed by %s", current_player->name, current_player, reason);
    fclose(file);
    outprf(usrnum);
    clrprf();
    prfmsg(61, current_player->name, reason);
    broadcast_world();
    print_game_message((char *)spr("%s\r", death_messages[(int)floor(game_random() * 6.0 + 0.0)]));
    outprf(usrnum);
    clrprf();
    if (obtbtv(0L, usaptr->userid, 0, 5)) delbtv();
    setmem(current_player, 400, 0);
    btupmt(usrnum, 0);
    show_entry_menu();
}

/* 4:2454  (part03[__BORLANDC__=1024]) */
/*
 * Flush the prepared message to other characters at these coordinates.
 */
void far _loadds broadcast_here(void)
{
    register int index;
    double x = current_player->x;
    double y = current_player->y;
    scan_player = game_players;
    for (index = 0; index < nterms; ++scan_player, ++index) {
        if (scan_player != current_player && (scan_player->flags & 2L)
            && scan_player->x == x && scan_player->y == y)
            outprf(index);
    }
    clrprf();
}

/* 4:254F  (part03[__BORLANDC__=1024]) */
/*
 * Flush the prepared message to every other character playing.
 */
void far _loadds broadcast_world(void)
{
    register int index;
    scan_player = game_players;
    for (index = 0; index < nterms; ++scan_player, ++index) {
        if (scan_player != current_player && (scan_player->flags & 2L))
            outprf(index);
    }
    clrprf();
}

/* 4:25D5  (part03[__BORLANDC__=1024]) */
/*
 * Choose the race or rank title, marking a character that owns a crown.
 */
char * far _loadds character_title(void *player_v, int alternate)
{
    p03a_EW_PLAYER *player = (p03a_EW_PLAYER *)player_v;
    int rank;
    register int index;
    index = rank = player->rank;
    switch (player->privilege) {
    case 0: index = rank; break;
    case 1: index = 7; break;
    case 2: index = 8; break;
    case 4: index = 9; break;
    case 3: index = 10; break;
    }
    index *= 2;
    if (index > 20) index = 22;
    if (alternate) ++index;
    if (player->crowns > 0) {
        strcpy(message_buffer, character_titles[index]);
        message_buffer[0] = '*';
        return message_buffer;
    }
    return character_titles[index];
}

/* data segment 10, offset 0020 */
char *near character_titles[] = {
  (void far *)" Magic User", (void far *)" MU", (void far *)" Fighter", (void far *)" F ", (void far *)" Elf", (void far *)" E ", (void far *)" Dwarf", (void far *)" D ", (void far *)" Halfling", (void far *)" H ", (void far *)" Experimento", (void far *)" EX", (void far *)" Super", (void far *)" S ",
  (void far *)" King", (void far *)" K ", (void far *)" Council of Wise", (void far *)" CW", (void far *)" Ex-Valar", (void far *)" EV", (void far *)" Valar", (void far *)" V ", (void far *)" ? ", (void far *)" ? "
};

/* data segment 10, offset 0080 */
int near region_messages[4][4] = {
  80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93,
  94, 95
};

/* data segment 10, offset 00A0 */
char *region_names[4][4] = {
  (void far *)"Anorien", (void far *)"Ithilien", (void far *)"Rohan", (void far *)"Lorien", (void far *)"Gondor", (void far *)"Mordor", (void far *)"Dunland", (void far *)"Rovanion", (void far *)"South Gondor", (void far *)"Khand", (void far *)"Eriador", (void far *)"The Iron Hills", (void far *)"Far Harad", (void far *)"Near Harad",
  (void far *)"The Northern Waste", (void far *)"Rhun"
};

/* 4:2684  (part03[__BORLANDC__=1024]) */
/*
 * Choose the region name and catalog description for this position.
 */
void far _loadds describe_location(void *player_v, int detailed)
{
    p03a_EW_PLAYER *player = (p03a_EW_PLAYER *)player_v;
    register int message;
    register int quadrant;
    double region;
    char *name;
    char description[80];
    if (player->privilege == 3) {
        prf("\033[K");
        prf("You are in Valhala\r");
    } else {
        if ((region = floor(world_distance(player->x, 0.0, player->y, 0.0) / 125.0 + 1.0)) >= 1000.0) {
            if ((fabs(player->x) > fabs(player->y)
                 ? fabs(player->x) : fabs(player->y)) > 1100000.0) {
                message = 97; name = "The Point of No Return";
            } else { message = 98; name = "The Ashen Mountains"; }
        } else if (region >= 55.0) { message = 99; name = "Morannon"; }
        else if (region >= 35.0) { message = 100; name = "Kennaquahair"; }
        else if (region >= 20.0) { message = 101; name = "The Dead Marshes"; }
        else if (region >= 9.0) { message = 102; name = "The Outer Waste"; }
        else if (region >= 5.0) { message = 103; name = "The Moors Adventurous"; }
        else if (player->x == 0.0 && player->y == 0.0) {
            message = 104; name = "The Lord's Chamber";
        } else {
            quadrant = player->x > 0.0 ? 1 : 0;
            quadrant += player->y >= 0.0 ? 2 : 0;
            message = (*(ew_region_messages__p03a *)((char *)&character_titles + 88))[(int)region][quadrant];
            name = (*(ew_region_names__p03a *)((char *)&region_messages + 16))[(int)region][quadrant];
        }
        if (detailed) {
            sprintf(description, " are in %s (%.0f,%.0f)", name, player->x, player->y);
            prf("\033[K");
            prf("%sYou%s%s\n", "\033[1;37m", description, "\033[1;36m");
        } else {
            prf("%s", "\033[1;36m");
            prfmsg(message);
        }
    }
}

/* macros of part04[__BORLANDC__=1024] */
#define REST ((p04a_EW_REST_PLAYER *)((ew_current_player__p04a)current_player))
#define KING ((p04a_EW_KING_PLAYER *)((ew_current_player__p04a)current_player))
#define VIEW ((p04a_EW_VISIBLE_PLAYER *)((ew_current_player__p04a)current_player))
#define EVENT ((p04a_EW_EVENT_PLAYER *)((ew_current_player__p04a)current_player))
#define MONEY ((p04a_EW_MONEY_PLAYER *)((ew_current_player__p04a)current_player))

/* 4:29D7  (part04[__BORLANDC__=1024]) */
/*
 * Roll for a wandering event and apply its reward or penalty.
 */
void far _loadds random_world_event(void)
{
    double amount;
    switch ((int)floor(0.0 + game_random() * 100.0)) {
    case 1:
    case 2:
        if (EVENT->poison > 0.0) {
            prf("You've found a medic! ");
            amount = floor(0.0 + game_random() * EVENT->gold);
            if (game_random() / 2.0 > (amount + 1.0) / (EVENT->gold > 1.0 ? EVENT->gold : 1.0))
                prf("Sorry, he wasn't interested in healing you.\r");
            else {
                prf("He agrees to heal you.\r");
                EVENT->poison = EVENT->poison - 1.0 < 0.0 ? 0.0 : EVENT->poison - 1.0;
                EVENT->gold -= amount;
            }
        }
        break;
    case 3:
        print_game_message((char *)(char *)"You've been caught raping and pillaging!");
        EVENT->experience += 4000.0;
        EVENT->sin += 0.5;
        break;
    case 4:
        amount = floor(10.0 + game_random() * 75.0);
        sprintf(message_buffer, "You've found %.0f gold pieces", amount);
        print_game_message((char *)spr("%s", message_buffer));
        award_treasure(amount, 0.0);
        break;
    case 5:
        if (EVENT->sin > 1.0) {
            print_game_message((char *)(char *)"You've found a Holy Orb!");
            EVENT->sin -= 0.25;
        }
        break;
    case 6:
        if (EVENT->poison > 0.0) {
            print_game_message((char *)(char *)"You've been healed of your poison");
            EVENT->poison = 0.0;
        }
        break;
    case 7:
        print_game_message((char *)(char *)"You've found some holy water.");
        ++EVENT->holy_water;
        break;
    case 8:
        prf("You've met a Guru... ");
        if (game_random() * EVENT->sin > 1.0)
            prf("You disgusted him with your sins!\r");
        else if (EVENT->poison > 0.0) {
            prf("He looked kindly upon you, and cured you.\r");
            EVENT->poison = 0.0;
        } else {
            prf("He rewarded you for your virtue.\r");
            EVENT->brains += 50.0;
            EVENT->bonus_health += 2.0;
        }
        break;
    case 9:
        print_game_message((char *)(char *)"You've found an amulet.");
        ++EVENT->amulets;
        break;
    case 10:
        if (EVENT->blind) {
            print_game_message((char *)(char *)"You've regained your sight!");
            EVENT->blind = 0;
        }
        break;
    default:
        if (EVENT->poison > 0.0) {
            amount = (*(ew_races__p04a *)&race_templates)[EVENT->race].poison_factor * EVENT->poison * EVENT->base_health / 600.0;
            if (EVENT->health > EVENT->base_health / 10.0 && EVENT->health > amount + 5.0) {
                EVENT->health -= amount;
                print_game_message((char *)(char *)"You feel the poison seep deeper into your blood.");
            }
        }
        break;
    }
}

/* 4:2F31  (part04[__BORLANDC__=1024]) */
/*
 * Credit gold and gems, then collect the king's share as tax.
 */
void far _loadds award_treasure(double gold, double gems)
{
    FILE *file;
    double amount, tax;
    MONEY->gold += gold;
    MONEY->gems += gems;
    tax = (1000.0 * gems + gold) * 0.07;
    if (MONEY->gold < tax) {
        amount = floor(tax / 1000.0 + 1.0);
        if (MONEY->gems >= amount) {
            MONEY->gems -= amount;
            MONEY->gold += amount * 1000.0;
        } else {
            MONEY->gold += MONEY->gems * 1000.0;
            MONEY->gems = 0.0;
            tax = MONEY->gold;
        }
    }
    MONEY->gold -= tax;
    if ((file = fopen("gold", "r+")) != 0) {
        amount = 0.0;
        fread(&amount, 8, 1, file);
        amount += floor(tax);
        fseek(file, 0L, 0);
        fwrite(&amount, 8, 1, file);
        fclose(file);
    }
}

/* 4:3175  (part04[__BORLANDC__=1024]) */
/*
 * Save the previous play state, or restore it after an encounter.
 */
void far _loadds change_play_state(int state)
{
    if (state == -1)
        ((ew_current_player__p04a)current_player)->state = ((ew_current_player__p04a)current_player)->saved_state;
    else {
        ((ew_current_player__p04a)current_player)->saved_state = ((ew_current_player__p04a)current_player)->state;
        ((ew_current_player__p04a)current_player)->state = state;
    }
}

/* 4:31D6  (part04[__BORLANDC__=1024]) */
/*
 * Restore energy and mana, with a chance of disturbing a monster.
 */
void far _loadds recover_character(int mode)
{
    REST->health += (REST->base_health + REST->bonus_health) / 15.0
                  + REST->level / 3.0 + 2.0;
    REST->health = REST->health < REST->base_health + REST->bonus_health
                 ? REST->health : REST->base_health + REST->bonus_health;
    if (REST->state != 3) {
        REST->energy += (REST->experience + REST->level) / 4.0;
        if (mode == 1 && game_random() < 0.2 && REST->state == 2 && !REST->flag)
            monster_encounter(-1);
    }
}

/* 4:335D  (part04[__BORLANDC__=1024]) */
/*
 * Show active characters subject to blindness and cloaking rules.
 */
void far _loadds list_players(void)
{
    int i;
    if (VIEW->blind)
        print_game_message((char *)(char *)"Being blind, you cannot see anyone.");
    else {
        prf("Name                  X        Y   Lvl  Type  User-ID             Status\r");
        prf("------------------------------------------------------------------------\r");
        (*(ew_scan_player__p04a *)&scan_player) = ((ew_players__p04a)game_players);
        for (i = 0; i < nterms; ++(*(ew_scan_player__p04a *)&scan_player), ++i) {
            if ((((ew_scan_player__p04a)scan_player)->flags & 2) != 0) {
                if (((ew_scan_player__p04a)scan_player)->player_class != 3 || ((ew_scan_player__p04a)scan_player)->state != 3 || hasmkey(2)) {
                    prf("%-15s", ((ew_scan_player__p04a)scan_player)->description);
                    if ((((ew_scan_player__p04a)scan_player)->state != 3 || (VIEW->player_class == 3 && VIEW->vision)) && ((ew_scan_player__p04a)scan_player)->player_class != 3) {
                        sprintf(message_buffer, "%8.0f %8.0f", ((ew_scan_player__p04a)scan_player)->x, ((ew_scan_player__p04a)scan_player)->y);
                        prf("%s", message_buffer);
                    } else
                        sprintf(message_buffer, "%8s %8s", "?", "?");
                    sprintf(message_buffer, "%6.0f  %s   %-20s%s", ((ew_scan_player__p04a)scan_player)->level,
                            character_title(((ew_scan_player__p04a)scan_player), 1), ((ew_scan_player__p04a)scan_player),
                            character_status(((ew_scan_player__p04a)scan_player)));
                    prf((*(ew_line_format__p04a *)&"%s\r"), message_buffer);
                }
            }
        }
    }
}

/* 4:3582  (part04[__BORLANDC__=1024]) */
/*
 * Save the current character and refresh its high-score entry.
 */
void far _loadds save_character(void)
{
    if (obtbtv(0, usaptr->userid, 0, 5))
        updbtv(((ew_current_player__p04a)current_player));
    update_high_score();
}

/* 4:35C9  (part04[__BORLANDC__=1024]) */
/*
 * Insert a high-score record or improve the character's existing entry.
 */
void far _loadds update_high_score(void)
{
    p04a_EW_SCORE score;
    int found;

    found = 0;
    setbtv(high_scores_database);
    do {
    if (obtbtv(&score, 0, 1, 13)) {
        do {
            gabbtv(&score, absbtv(), 1);
            if (strcmp((char *)((ew_current_player__p04a)current_player), score.name) == 0) {
                found = 1;
                break;
            }
        } while (qnpbtv(57));
    if (found) {
        if (((p04a_EW_SCORE_PLAYER *)((ew_current_player__p04a)current_player))->level > score.level) {
            strcpy(score.description, ((p04a_EW_SCORE_PLAYER *)((ew_current_player__p04a)current_player))->description);
            score.level = ((p04a_EW_SCORE_PLAYER *)((ew_current_player__p04a)current_player))->level;
            strcpy(score.type, character_title(((ew_current_player__p04a)current_player), 0));
            updbtv(&score);
        }
        break;
    }
    }
    {
        strcpy(score.name, (char *)((ew_current_player__p04a)current_player));
        strcpy(score.description, ((p04a_EW_SCORE_PLAYER *)((ew_current_player__p04a)current_player))->description);
        score.level = ((p04a_EW_SCORE_PLAYER *)((ew_current_player__p04a)current_player))->level;
        strcpy(score.type, character_title(((ew_current_player__p04a)current_player), 0));
        insbtv(&score);
    }
    } while (0);
    rstbtv();
}

/* 4:376E  (part04[__BORLANDC__=1024]) */
/*
 * Print up to ten high-score records in database order.
 */
void far _loadds show_high_scores(void)
{
    p04a_EW_SCORE score;
    char prefix[20];
    int i;

    i = 0;
    setbtv(high_scores_database);
    if (obtbtv(&score, 0, 1, 13)) {
        do {
            gabbtv(&score, absbtv(), 1);
            if (i == 0)
                strcpy(prefix, (*(ew_score_first__p04a *)&"\033[1;37m"));
            else
                strcpy(prefix, "\033[1;31m");
            ++i;
            sprintf(message_buffer, "%s %-20s (%-20s) Level: %6.0f  Type: %s", prefix, score.description,
                    score.name, score.level, score.type);
            prf((*(ew_line_format__p04a *)&"%s\r"), message_buffer);
        } while (qnpbtv(57) && i < 10);
    } else
        prf((*(ew_line_format__p04a *)&"%s\r"), center_game_text("<< No Scores Available Yet >>", 79));
    rstbtv();
}

/* 4:3861  (part04[__BORLANDC__=1024]) */
/*
 * Select the trading state and display its catalog greeting.
 */
void far _loadds enter_trading_post(void)
{
    change_play_state(6);
    prfmsg(73);
}

/* 4:3878  (part04[__BORLANDC__=1024]) */
/*
 * Transfer an unattended throne and announce the new king.
 */
void far _loadds claim_throne(void)
{
    FILE *file;
    p04a_EW_KING_PLAYER player;

    if (KING->player_class < 1) {
        setbtv(players_database);
        if (obtbtv(&player, 0, 0, 12)) {
            do {
                gabbtv(&player, absbtv(), 0);
                if (player.player_class == 1) {
                    if (player.state != 1) {
                        print_game_message((char *)(char *)"The king is playing, so you cannot steal this throne!");
                        move_current_player(0.0, 0.0, 2);
                        show_surroundings();
                        rstbtv();
                        return;
                    }
                    player.player_class = 0;
                    if (player.counter)
                        --player.counter;
                    updbtv(&player);
                    break;
                }
            } while (qnpbtv(56));
        }
        rstbtv();
        outprf(usrnum);
        clrprf();
        prf("All hail the new king %s!\r", KING->description);
        broadcast_world();
        KING->player_class = 1;
        print_game_message((char *)(char *)"You have become king!");
        save_character();
        fseek(void_file, 0L, 0);
        fread(grail_location, 18, 1, void_file);
        file = fopen("void", "w");
        fwrite(grail_location, 18, 1, file);
        fclose(file);
    }
}

/* 4:3A36  (part04[__BORLANDC__=1024]) */
/*
 * Print the selected command's help or offer the topic list.
 */
void far _loadds show_command_help(void)
{
    if (help_message > -1)
        prfmsg(help_message);
    else
        prf("Type HELP or ? for a list of help topics\r");
}

/* 4:3A69  (part04[__BORLANDC__=1024]) */
/*
 * Print a game message through catalog entry 76.
 */
void print_game_message(char *value)
{
    prfmsg(76, value);
}

/* 4:3A85  (part04[__BORLANDC__=1024]) */
/*
 * Describe the current region and the nearby characters.
 */
void far _loadds show_surroundings(void)
{
    describe_location(((ew_current_player__p04a)current_player), 0);
    prf("%s", "\033[1;32m");
    show_nearby_players();
}

typedef char assert_e4_player_size[sizeof(p03a_EW_PLAYER) == 400 ? 1 : -1];
typedef char assert_e4_score_size[sizeof(p04a_EW_SCORE) == 100 ? 1 : -1];
