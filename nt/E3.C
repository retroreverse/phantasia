/* E3.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


/* text of data segment 8 (E3.C) the code names by its address: 97 places */

/* ---- part01[__BORLANDC__=1024]: types and declarations ---- */





void far _loadds command_stats(void);

typedef struct p01a_PhantasiaCommand {
    char *name /* +0x00 */;
    void (far *handler /* +0x04 */)(void);
    short flags /* +0x08 */;
    short reserved_0a /* +0x0A */;
} p01a_PhantasiaCommand;















void far _loadds show_entry_menu(void);
typedef struct {
    char reserved_00 /* +0x00 */[30];
    char name /* +0x1E */[21];
    unsigned long flags /* +0x33 */;
    char reserved_37 /* +0x37 */[400 - 55];
} p01a_CharacterRecord;








































void far _loadds phantasia_midnight(void);
void far _loadds show_menu(int state);
void far _loadds show_race_menu(void);
int far _loadds check_menu_range(int minimum, int maximum, int value);
int far _loadds answer_is_yes(void);
p01a_PhantasiaCommand * far _loadds find_command(char *name,
                                         p01a_PhantasiaCommand *table, int count);
void far _loadds command_stats(void);
int far _loadds phantasia_logon(void);
void far _loadds phantasia_shutdown(void);
void far _loadds enter_phantasia(void);
void far _loadds show_entry_menu(void);
void far _loadds phantasia_hangup(void);
void far _loadds leave_world(void);
void far _loadds load_world_files(void);
void far _loadds phantasia_init(void);
void far _loadds phantasia_init(void);
int far _loadds phantasia_logon(void);
void far _loadds phantasia_hangup(void);
void far _loadds phantasia_midnight(void);
void far _loadds phantasia_shutdown(void);
void far _loadds load_world_files(void);
p01a_PhantasiaCommand * far _loadds find_command(char *name,
                                         p01a_PhantasiaCommand *table, int count);
void far _loadds leave_world(void);
void far _loadds command_stats(void);
typedef struct {
    char reserved_00 /* +0x00 */[63];
    double level /* +0x3F */;
    char reserved_47 /* +0x47 */[128];
    double x /* +0xC7 */;
    double y /* +0xCF */;
} p01a_CharacterPosition;









void far _loadds command_north(void);
void far _loadds command_south(void);
void far _loadds command_east(void);
void far _loadds command_west(void);































































void far _loadds dispatch_command(void);





























void far _loadds show_game_status(void);






































void far _loadds roll_character(void);
void far _loadds enter_world(void);
int far _loadds phantasia_input(void);
void far _loadds show_menu(int state);
void far _loadds show_race_menu(void);
int far _loadds check_menu_range(int minimum, int maximum, int value);
int far _loadds answer_is_yes(void);
void far _loadds enter_world(void);
void far _loadds roll_character(void);
void far _loadds enter_phantasia(void);
void far _loadds show_entry_menu(void);
/* addresses first named by part01[__BORLANDC__=1024]: declared with its types */
extern p01a_PhantasiaCommand command_table[];
extern p01a_CharacterRecord * far current_player;

/* ---- part02[__BORLANDC__=1024]: types and declarations ---- */








void far _loadds command_who(void);








typedef char * far current_player__p02a;





void far _loadds travel_to(double x, double y, char *first, char *second);
void far _loadds announce_departure(char *player, char *text);
void far _loadds arrive_at(char *player, double x, double y, char *text);
void far _loadds command_look(void);
void far _loadds command_fight(void);
void far _loadds command_rest(void);
void far _loadds command_who(void);
void far _loadds command_suicide(void);
void far _loadds command_hunt(void);
void far _loadds command_cast(void);
void far _loadds command_cloak(void);
void far _loadds command_say(void);
void far _loadds command_announce(void);
void far _loadds reset_world_notices(void);
void far _loadds command_leave_shop(void);
void far _loadds command_motd(void);
void far _loadds command_scores(void);
void far _loadds command_collect(void);

struct p02a_nearby_player { char bytes /* +0x00 */[400]; };



struct p02a_help_entry { char *name /* +0x00 */; short unused /* +0x04 */[3]; short message /* +0x0A */; };

typedef struct p02a_help_entry near help_table__p02a[];

struct p02a_shop_entry { char *name /* +0x00 */; double price /* +0x04 */; };

void far _loadds travel_to(double x, double y, char *first, char *second);
void far _loadds announce_departure(char *player, char *text);
void far _loadds arrive_at(char *player, double x, double y, char *text);
void far _loadds command_look(void);
void far _loadds show_nearby_players(void);
void far _loadds command_fight(void);
void far _loadds command_rest(void);
void far _loadds command_who(void);
void far _loadds command_help(void);
void far _loadds command_suicide(void);
void far _loadds command_hunt(void);
void far _loadds command_cast(void);
void far _loadds command_cloak(void);
void far _loadds command_say(void);
void far _loadds command_announce(void);
void far _loadds reset_world_notices(void);
void far _loadds command_move(void);
void far _loadds command_buy(void);
void far _loadds command_leave_shop(void);
void far _loadds command_motd(void);
void far _loadds command_sysop(void);
void far _loadds command_scores(void);
void far _loadds command_collect(void);
void far _loadds travel_to(double x, double y, char *first, char *second);
void far _loadds announce_departure(char *player, char *text);
void far _loadds arrive_at(char *player, double x, double y, char *text);
void far _loadds command_look(void);
void far _loadds show_nearby_players(void);
void far _loadds command_fight(void);
void far _loadds command_rest(void);
void far _loadds command_who(void);
void far _loadds command_help(void);
void far _loadds command_suicide(void);
void far _loadds command_hunt(void);
void far _loadds command_cast(void);
void far _loadds command_cloak(void);
void far _loadds command_say(void);
void far _loadds command_announce(void);
void far _loadds reset_world_notices(void);
void far _loadds command_move(void);
void far _loadds command_buy(void);
void far _loadds command_leave_shop(void);
void far _loadds command_motd(void);
void far _loadds command_sysop(void);
void far _loadds command_scores(void);
void far _loadds command_collect(void);
/* addresses first named by part02[__BORLANDC__=1024]: declared with its types */
extern struct p02a_shop_entry far shop_inventory[];
extern char far too_far_text[];
extern char far no_improvement_text[];
extern int far help_message;
extern char far message_buffer[];
extern char * far current_monster;
extern char * far active_monsters;
extern struct p02a_nearby_player * far scan_player;
extern struct p02a_nearby_player * far game_players;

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




typedef p03a_EW_PLAYER * far ew_players__p03a;
typedef p03a_EW_PLAYER * far ew_current__p03a;
































typedef struct p03a_ew_world { double x /* +0x00 */, y /* +0x08 */; short state /* +0x10 */; } p03a_EW_WORLD;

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
extern FILE *far void_file;
extern p03a_EW_WORLD far grail_location;

/* 3:0000  (part01[__BORLANDC__=1024]) */
/*
 * Find a command in the alphabetically sorted command table.
 */
p01a_PhantasiaCommand * far _loadds find_command(char *name,
                                         p01a_PhantasiaCommand *table, int count)
{
    int comparison;
    p01a_PhantasiaCommand *first = table;
    p01a_PhantasiaCommand *middle;
    p01a_PhantasiaCommand *last = table + (count - 1);
    while (first <= last) {
        middle = first + (int)(last - first) / 2;
        if ((comparison = strcmp(name, middle->name)) < 0) {
            if (middle == first)
                break;
            last = middle - 1;
        } else if (comparison > 0) {
            if (middle == last)
                break;
            first = middle + 1;
        } else {
            return middle;
        }
    }
    return 0;
}

/* data segment 8, offset 0000 */
p01a_PhantasiaCommand command_table[] = {
  (void far *)"?", command_help, 0, 0xffff, (void far *)"ally", command_fight, 0, 0xffff, (void far *)"ann", command_announce, 0, 0xffff, (void far *)"announce", command_announce,
  0, 43, (void far *)"bestow", command_bestow, 0, 41, (void far *)"bless", command_bless, 0, 32, (void far *)"buy", command_buy, 0, 54,
  (void far *)"cast", command_cast, 0, 50, (void far *)"cloak", command_cloak, 0, 47, (void far *)"curse", command_curse, 0, 31, (void far *)"e", command_east,
  0, 0xffff, (void far *)"east", command_east, 0, 0xffff, (void far *)"eva", command_fight, 0, 0xffff, (void far *)"evade", command_fight, 0, 0xffff,
  (void far *)"heal", command_heal, 0, 38, (void far *)"help", command_help, 0, 0xffff, (void far *)"high", command_scores, 0, 0xffff, (void far *)"leave", command_leave_shop,
  0, 52, (void far *)"look", command_look, 0, 45, (void far *)"luckout", command_fight, 0, 0xffff, (void far *)"mel", command_fight, 0, 0xffff,
  (void far *)"melee", command_fight, 0, 0xffff, (void far *)"motd", command_motd, 1, 0xffff, (void far *)"move", command_move, 0, 37, (void far *)"n", command_north,
  0, 0xffff, (void far *)"nick", command_fight, 0, 0xffff, (void far *)"north", command_north, 0, 0xffff, (void far *)"players", command_who, 0, 40,
  (void far *)"rest", command_rest, 0, 53, (void far *)"s", command_south, 0, 0xffff, (void far *)"say", command_say, 0, 44, (void far *)"seek", command_seek,
  0, 30, (void far *)"ski", command_fight, 0, 0xffff, (void far *)"skirmish", command_fight, 0, 0xffff, (void far *)"south", command_south, 0, 0xffff,
  (void far *)"sta", command_stats, 0, 0xffff, (void far *)"stats", command_stats, 0, 46, (void far *)"status", command_status, 0, 35, (void far *)"suicide", command_suicide,
  0, 49, (void far *)"sum", command_hunt, 0, 0xffff, (void far *)"summon", command_hunt, 0, 48, (void far *)"sys", command_sysop, 1, 0xffff,
  (void far *)"taxes", command_collect, 0, 42, (void far *)"transport", command_transport, 0, 36, (void far *)"use", command_fight, 0, 51, (void far *)"w", command_west,
  0, 0xffff, (void far *)"west", command_west, 0, 0xffff, (void far *)"x", leave_world, 0, 0xffff
};

/* 3:00DC  (part01[__BORLANDC__=1024]) */
/*
 * Look up a command, check its flags and call its handler.
 */
void far _loadds dispatch_command(void)
{
    p01a_PhantasiaCommand *command;
    char *p;
    register int count;
    char *responses[54] = {
        "56", "Type '?' for help.", "Invalid command.",
        "What?", "WHAT?!", "You must be out of your mind!",
        "You're killing me.", "Are you sure?", "Are you sure you know what you are doing?",
        "Aww, come on!", "That makes no sense.", "I beg your pardon.",
        "Degreelessness mode on.", "Degreelessness mode off.", "Syntax error.",
        "That doesn't compute.", "I don't understand you.", "\?\??",
        "Sure. Piece of cake.", "Error.", "You can't do that!",
        "Help!", "Come again?", "Sorry?",
        "Sorry, I'm not sure I understand you.", "What's your point?", "Unknown command.",
        "Command not found.", "What game do you think you are playing anyway?", "Somehow, you think that would never work.",
        "Don't be ridiculous!", "lfae aierty agnxzcg?", "Soyha, azho bouate!",
        "I don't fully understand you.", "Why would anybody want to do THAT?", "Yes, yes, now tell me about your childhood.",
        "Satisfied?", "Something is wrong here.", "There's something wrong with YOU.",
        "You leap up 9' and perform a miraculous 5xSpiral in the air.", "Aivan sairas kaveri kun tuollaista aikoo puuhata!", "I see little point in doing that.",
        "Oh, really?", "Very funny.", "You've got to be kidding!",
        "I'm not amused.", "I must have misheard you.", "Nothing happens.",
        "Where did you learn THAT command?", "When all else fails, read the instructions.", "Why not read the instructions first?",
        "Cut it out!", "Nothing interesting happens.", "Just how exactly am I supposed to do THAT?"
    };
    int choice;
    count = 54;
    choice = (int)floor(1.0 + (count - 1.0) * game_random());
    if (margc == 0) {
        if (usrptr->flags & INJOIP)
            prf("\r");
        else {
            recover_character(0);
            print_game_message(spr("%s", responses[choice]));
        }
    } else {
        p = margv[0];
        while (*p) {
            *p = tolower(*p);
            p++;
        }
        if ((command = find_command(margv[0], command_table, 48)) != 0) {
            if (command->flags != 1 || hasmkey(2)) {
                command->handler();
                return;
            }
        } else
            recover_character(0);
        print_game_message(spr("%s", responses[choice]));
    }
}

/* 3:021B  (part01[__BORLANDC__=1024]) */
/*
 * Leave play when the character's current state permits it.
 */
void far _loadds leave_world(void)
{
    switch (*(short *)((char *)current_player + 258)) {
    case 5:
        prfmsg(70);
        break;
    case 6:
        prfmsg(71);
        break;
    default:
        outprf(usrnum);
        clrprf();
        prfmsg(63, current_player->name);
        broadcast_world();
        btupmt(usrnum, 0);
        current_player->flags &= ~2L;
        change_play_state(1);
        save_character();
        clrprf();
        show_entry_menu();
        break;
    }
}

/* 3:02C1  (part01[__BORLANDC__=1024]) */
/*
 * Display the character's detailed statistics.
 */
void far _loadds command_stats(void)
{
    show_character_stats();
}

/* 3:02CE  (part01[__BORLANDC__=1024]) */
/*
 * Move north by the character's allowed travel distance.
 */
void far _loadds command_north(void)
{
    double x, y;
    x = ((p01a_CharacterPosition *)current_player)->x;
    y = ((p01a_CharacterPosition *)current_player)->y +
        (1.0 + ((p01a_CharacterPosition *)current_player)->level * 1.5);
    travel_to(x, y, "just moved off to the north", "just entered from the south");
}

/* 3:0347  (part01[__BORLANDC__=1024]) */
/*
 * Move south by the character's allowed travel distance.
 */
void far _loadds command_south(void)
{
    double x, y;
    x = ((p01a_CharacterPosition *)current_player)->x;
    y = ((p01a_CharacterPosition *)current_player)->y -
        (1.0 + ((p01a_CharacterPosition *)current_player)->level * 1.5);
    travel_to(x, y, "just moved off to the south", "just entered from the north");
}

/* 3:03C3  (part01[__BORLANDC__=1024]) */
/*
 * Move east by the character's allowed travel distance.
 */
void far _loadds command_east(void)
{
    double x, y;
    x = ((p01a_CharacterPosition *)current_player)->x +
        (1.0 + ((p01a_CharacterPosition *)current_player)->level * 1.5);
    y = ((p01a_CharacterPosition *)current_player)->y;
    travel_to(x, y, "just moved off to the east", "just entered from the west");
}

/* 3:043C  (part01[__BORLANDC__=1024]) */
/*
 * Move west by the character's allowed travel distance.
 */
void far _loadds command_west(void)
{
    double x, y;
    x = ((p01a_CharacterPosition *)current_player)->x -
        (1.0 + ((p01a_CharacterPosition *)current_player)->level * 1.5);
    y = ((p01a_CharacterPosition *)current_player)->y;
    travel_to(x, y, "just moved off to the west", "just entered from the east");
}

/* macros of part02[__BORLANDC__=1024] */
#define PLAYER_FORMAT ((char *)"***\r%s %s!\r")
#define PROMPT_FORMAT ((char *)"Suicide")
#define PLAYER_WORD(off) (*(int *)(((current_player__p02a)current_player) + (off)))
#define PLAYER_DOUBLE(off) (*(double *)(((current_player__p02a)current_player) + (off)))
#define SCAN_WORD(off) (*(short *)((char *)scan_player + (off)))
#define SCAN_DOUBLE(off) (*(double *)((char *)scan_player + (off)))
#define HELP_TABLE (*(help_table__p02a *)&command_table)

/* 3:04B8  (part02[__BORLANDC__=1024]) */
/*
 * Announce a departure and arrival if the character can travel.
 */
void far _loadds travel_to(double x, double y, char *first, char *second)
{
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(0x102) == 2 || PLAYER_WORD(0x102) == 3) {
        announce_departure(((current_player__p02a)current_player), first);
        arrive_at(((current_player__p02a)current_player), x, y, second);
    } else prfmsg(24);
}

/* 3:0559  (part02[__BORLANDC__=1024]) */
/*
 * Tell the other characters here that this character is leaving.
 */
void far _loadds announce_departure(char *player, char *text)
{
    prf(PLAYER_FORMAT, player + 30, text);
    broadcast_here();
}

/* 3:0586  (part02[__BORLANDC__=1024]) */
/*
 * Move the character, announce its arrival and check the new surroundings.
 */
void far _loadds arrive_at(char *player, double x, double y, char *text)
{
    move_current_player(x, y, 0);
    prf(PLAYER_FORMAT, player + 30, text);
    broadcast_here();
    show_surroundings();
    random_world_event();
    if (game_random() < 0.2 && PLAYER_WORD(0x102) == 2)
        monster_encounter(-1);
}

/* 3:0610  (part02[__BORLANDC__=1024]) */
/*
 * Describe the current place and any monster attacking the character.
 */
void far _loadds command_look(void)
{
    current_monster = active_monsters + usrnum * 128;
    show_surroundings();
    if (PLAYER_WORD(258) == 5) {
        sprintf(message_buffer, ((char *)"You are being attacked by %s, EXP: %.0f (Size: %.0f)"), ((current_player__p02a)current_player) + 298,
                   *(double *)(current_monster + 34), PLAYER_DOUBLE(274));
        print_game_message(spr(((char *)"%s"), message_buffer));
    }
}

/* 3:06D0  (part02[__BORLANDC__=1024]) */
/*
 * List characters here and in the four neighboring directions.
 */
void far _loadds show_nearby_players(void)
{
    int count;
    int seen[4];
    char direction[10];
    double x, y;
    int dx[4] = {0, 0, 1, -1};
    int dy[4] = {1, -1, 0, 0};
    int players[100];
    char names[100];
    char *dirs[4] = {"north", "south", "east", "west"};
    register int i, j;
    count = 0;
    setmem(names, 100, 0);
    for (i = 0; i < 4; ++i) seen[i] = 0;
    strcpy(direction, ((char *)" "));
    x = PLAYER_DOUBLE(199);
    y = PLAYER_DOUBLE(207);
    for (scan_player = game_players, i = 0; i < nterms; ++scan_player, ++i) {
        if ((char *)scan_player != ((current_player__p02a)current_player) && (*(unsigned long *)((char *)scan_player + 0x33) & 2L)) {
            if (SCAN_DOUBLE(0xc7) == x && SCAN_DOUBLE(0xcf) == y)
                players[count++] = i;
            else {
                for (j = 0; j < 4; ++j) {
                    if (SCAN_DOUBLE(0xc7) - dx[j] == PLAYER_DOUBLE(0xc7) &&
                        SCAN_DOUBLE(0xcf) - dy[j] == PLAYER_DOUBLE(0xcf) &&
                        SCAN_WORD(0x102) == 3 && seen[j] == 0) {
                        strcpy(direction, ((char *)" to the "));
                        strcat(names, dirs[j]);
                        strcat(names, ((char *)", "));
                        seen[j] = 1;
                    }
                }
            }
        }
    }
    if (count > 0) {
        for (i = 0; i < count; ++i) {
            prf(((char *)"%s"), (char *)&game_players[players[i]] + 30);
            if (i < count - 1) prf(((char *)", "));
            else prf(((char *)" "));
            if (i == count - 2 && count > 1) prf(((char *)"and "));
        }
        if (count > 1) prf(((char *)"are here with you.\r"));
        else prf(((char *)"is here.\r"));
    }
    if (names[0]) {
        names[strlen(names) - 2] = 0;
        prfmsg(72, direction, names);
    }
}

/* 3:0A10  (part02[__BORLANDC__=1024]) */
/*
 * Translate the combat command into a player attack choice.
 */
void far _loadds command_fight(void)
{
    if (PLAYER_WORD(258) == 5) {
        if (sameto(margv[0], ((char *)"melee")))
            player_attack(1);
        else if (sameto(margv[0], ((char *)"skirmish")))
            player_attack(2);
        else if (sameto(margv[0], ((char *)"evade")))
            player_attack(3);
        else if (sameto(margv[0], ((char *)"nick")))
            player_attack(5);
        else if (sameto(margv[0], ((char *)"ally")) ||
                 sameto(margv[0], ((char *)"luckout")))
            player_attack(6);
        else if (margc == 2) {
            if (sameto(margv[0], ((char *)"use")) &&
                sameto(margv[1], ((char *)"ring")))
                player_attack(7);
        } else
            show_command_help();
    } else
        prfmsg(25);
}

/* 3:0B61  (part02[__BORLANDC__=1024]) */
/*
 * Announce a rest and recover energy and mana.
 */
void far _loadds command_rest(void)
{
    outprf(usrnum);
    clrprf();
    prfmsg(55, ((current_player__p02a)current_player) + 30);
    broadcast_here();
    recover_character(1);
    prfmsg(56);
}

/* 3:0BAF  (part02[__BORLANDC__=1024]) */
/*
 * List the characters currently playing.
 */
void far _loadds command_who(void)
{
    list_players();
}

/* 3:0BBF  (part02[__BORLANDC__=1024]) */
/*
 * List help topics or select the requested catalog entry.
 */
void far _loadds command_help(void)
{
    int i, columns;
    struct p02a_help_entry *entry;
    outprf(usrnum);
    clrprf();
    if (margc < 2) {
        columns = 0;
        prf(((char *)"%sAvailable Help Keywords:\r\r"), ((char *)"\033[1;33m"));
        for (i = 0; i < 48; ++i) {
            if (HELP_TABLE[i].message > -1) {
                prf(((char *)"%s%-10s  "), ((char *)"\033[1;36m"), HELP_TABLE[i].name);
                ++columns;
                if (columns > 5) {
                    prf(((char *)"\r"));
                    columns = 0;
                }
            }
        }
        prf(((char *)"%s"), ((char *)"\033[1;37m"));
        prfmsg(26);
    } else if (sameas(margv[1], ((char *)"combat"))) prfmsg(34);
    else if (sameas(margv[1], ((char *)"council"))) prfmsg(28);
    else if (sameas(margv[1], ((char *)"valars"))) prfmsg(29);
    else if (sameas(margv[1], ((char *)"hints"))) prfmsg(33);
    else {
        if ((entry = find_command(margv[1], HELP_TABLE, 48)) != 0) {
            help_message = entry->message;
            show_command_help();
        } else prfmsg(27);
    }
}

/* 3:0D32  (part02[__BORLANDC__=1024]) */
/*
 * End the character's life by its own choice.
 */
void far _loadds command_suicide(void)
{
    outprf(usrnum);
    clrprf();
    character_death(PROMPT_FORMAT);
}

/* 3:0D5B  (part02[__BORLANDC__=1024]) */
/*
 * Start a monster encounter when hunting is allowed.
 */
void far _loadds command_hunt(void)
{
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(258) == 5)
        prfmsg(58);
    else if (PLAYER_WORD(290) != 0)
        prfmsg(59);
    else if (PLAYER_WORD(244) == 3)
        prfmsg(60);
    else {
        PLAYER_DOUBLE(191) += 1e-06;
        prfmsg(57);
        monster_encounter(-1);
    }
}

/* 3:0DF6  (part02[__BORLANDC__=1024]) */
/*
 * Translate a spell name into its combat spell choice.
 */
void far _loadds command_cast(void)
{
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(258) == 5) {
        if (margc == 2) {
            if (sameas(margv[1], ((char *)"calamity"))) cast_combat_spell(1);
            else if (sameas(margv[1], ((char *)"magicbolt"))) cast_combat_spell(2);
            else if (sameas(margv[1], ((char *)"forcefield"))) cast_combat_spell(3);
            else if (sameas(margv[1], ((char *)"transform"))) cast_combat_spell(4);
            else if (sameas(margv[1], ((char *)"might"))) cast_combat_spell(5);
            else if (sameas(margv[1], ((char *)"vanish"))) cast_combat_spell(6);
            else if (sameas(margv[1], ((char *)"transport"))) cast_combat_spell(7);
            else if (sameas(margv[1], ((char *)"paralyze"))) cast_combat_spell(8);
            else print_game_message(((char *)"Unknown spell..."));
        } else show_command_help();
    } else prfmsg(25);
}

/* 3:0F77  (part02[__BORLANDC__=1024]) */
/*
 * Spend mana to cloak, or remove the character's cloak.
 */
void far _loadds command_cloak(void)
{
    outprf(usrnum);
    clrprf();
    if (!(PLAYER_DOUBLE(0x3f) < 7.0 ||
          PLAYER_DOUBLE(143) < 20.0)) {
        if (PLAYER_WORD(258) == 2) {
            if (PLAYER_DOUBLE(151) < 35.0)
                print_game_message(((char *)"Not enough mana to cloak."));
            else {
                PLAYER_DOUBLE(151) -= 35.0;
                change_play_state(3);
                print_game_message(((char *)"You shroud yourself in a veil of darkness..."));
            }
        } else if (PLAYER_WORD(258) == 3) {
            print_game_message(((char *)"Okay, you're not cloaked anymore."));
            change_play_state(2);
        } else prfmsg(24);
    } else print_game_message(((char *)"You don't have the ability to cloak right now..."));
}

/* 3:108B  (part02[__BORLANDC__=1024]) */
/*
 * Send the user's words to the other characters at this location.
 */
void far _loadds command_say(void)
{
    outprf(usrnum);
    clrprf();
    if (margc == 1)
        prfmsg(65);
    else {
        prf(((char *)"\r%s %ss: "), ((current_player__p02a)current_player) + 30, margv[0]);
        rstrin();
        prf(((char *)"%s\r"), margv[1]);
        broadcast_here();
        prfmsg(68);
    }
}

/* 3:1113  (part02[__BORLANDC__=1024]) */
/*
 * Broadcast the user's announcement to everyone playing.
 */
void far _loadds command_announce(void)
{
    outprf(usrnum);
    clrprf();
    if (margc == 1)
        prfmsg(65);
    else {
        prf(((char *)"***\rAnnouncement from %s: "), ((current_player__p02a)current_player) + 30);
        rstrin();
        prf(((char *)"%s\r"), margv[1]);
        broadcast_world();
        print_game_message(((char *)"Announcment sent..."));
    }
}

/* 3:1196  (part02[__BORLANDC__=1024]) */
/*
 * Recreate the death notice, message of the day and treasury files.
 */
void far _loadds reset_world_notices(void)
{
    char *files[4] = {"lastdead", "motd", "gold", 0};
    char **name;
    int handle;
    FILE *file;
    for (name = files; *name; ++name) {
        if ((file = fopen(*name, ((char *)"r"))) != 0) {
            fclose(file);
            unlink(*name);
        }
        if ((handle = creat(*name, 432)) < 0)
            catastro(((char *)"PHANT: Cannot create %s."), *name);
        close(handle);
    }
    print_game_message(((char *)"All files reset!"));
}

/* 3:125A  (part02[__BORLANDC__=1024]) */
/*
 * Check the requested coordinates against the character's travel allowance.
 */
void far _loadds command_move(void)
{
    double x, y;
    outprf(usrnum);
    clrprf();
    if (margc != 3)
        show_command_help();
    else if (PLAYER_WORD(0x102) == 2 || PLAYER_WORD(0x102) == 3) {
        x = atol(margv[1]);
        y = atol(margv[2]);
        if (PLAYER_DOUBLE(63) * 1.5 + 1.0 <
            world_distance(PLAYER_DOUBLE(0xc7), x, PLAYER_DOUBLE(0xcf), y) && !hasmkey(2))
            prf(too_far_text);
        else {
            move_current_player(x, y, 0);
            show_surroundings();
        }
    } else print_game_message(((char *)"You can't use the MOVE command right now."));
}

/* 3:13CD  (part02[__BORLANDC__=1024]) */
/*
 * Quote the trading post's stock and handle a purchase.
 */
void far _loadds command_buy(void)
{
    double quantity, cost, special_cost;
    int cheated = 0;
    register int available, i;
    available = (int)(sqrt(fabs(PLAYER_DOUBLE(199) / 100.0)) + 1.0);
    available = available > 7 ? 7 : available;
    special_cost = (PLAYER_DOUBLE(63) + 5.0) * 1000.0;
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(258) != 6) print_game_message(((char *)"You're not at a trading post! Go find one..."));
    else {
        if (margc == 1) {
            prf(((char *)"What what would you like to buy?\r"));
            for (i = 0; i < available; ++i) {
                if (i == 6) cost = special_cost;
                else cost = shop_inventory[i].price;
                sprintf(message_buffer, ((char *)"(%d) %-12s: %6.0f"), i + 1, shop_inventory[i].name, cost);
                prf(((char *)"%s\r"), message_buffer);
            }
        } else {
            update_character();
            if (available > 0 && sameas(margv[1], ((char *)"mana"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[0].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"Mana is one per %.0f gold piece. You don't have enough!\r"), shop_inventory[0].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else {
                            PLAYER_DOUBLE(151) += quantity;
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 1 && sameas(margv[1], ((char *)"shield"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[1].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"Shields are %.0f gp per +1. You don't have enough!\r"), shop_inventory[1].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else if (PLAYER_DOUBLE(111) > quantity) prf(no_improvement_text);
                    else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else {
                            PLAYER_DOUBLE(111) = quantity;
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 2 && sameas(margv[1], ((char *)"book"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[2].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"A book costs %.0f gp. You don't have enough!\r"), shop_inventory[2].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else if (PLAYER_DOUBLE(0x3f) / 10.0 < game_random() * quantity && quantity != 1.0) {
                            print_game_message(((char *)"You blew your mind!"));
                            PLAYER_DOUBLE(159) /= 5.0;
                        } else {
                            PLAYER_DOUBLE(159) += floor(quantity) * floor(game_random() * 8.0 + 20.0);
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 3 && sameas(margv[1], ((char *)"sword"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[3].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"Swords are %.0f gp per +1. You don't have enough!\r"), shop_inventory[3].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else if (PLAYER_DOUBLE(79) > quantity) prf(no_improvement_text);
                    else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else {
                            PLAYER_DOUBLE(79) = quantity;
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 4 && sameas(margv[1], ((char *)"charm"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[4].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"A charm costs %.0f gp. You don't have enough!\r"), shop_inventory[4].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else {
                            PLAYER_WORD(250) += quantity;
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 5 && sameas(margv[1], ((char *)"quicksilver"))) {
                if (margc == 3) {
                    quantity = atol(margv[2]);
                    cost = shop_inventory[5].price * quantity;
                    if (PLAYER_DOUBLE(175) < cost) {
                        sprintf(message_buffer, ((char *)"Quicksilver is %.0f gp per +1. You don't have enough!\r"), shop_inventory[5].price);
                        print_game_message(spr(((char *)"%s"), message_buffer));
                    } else if (PLAYER_DOUBLE(127) > quantity) prf(no_improvement_text);
                    else {
                        PLAYER_DOUBLE(175) -= cost;
                        if (game_random() < 0.02) cheated = 1;
                        else {
                            PLAYER_DOUBLE(127) = quantity;
                            prfmsg(75);
                        }
                    }
                } else prfmsg(74);
            } else if (available > 6 && sameas(margv[1], ((char *)"blessing"))) {
                if (PLAYER_WORD(268) != 0) print_game_message(((char *)"You already have a blessing."));
                else if (PLAYER_DOUBLE(175) < special_cost) {
                    sprintf(message_buffer, ((char *)"A blessing requires a %.0f gp donation. You don't have enough!"), special_cost);
                    print_game_message(spr(((char *)"%s"), message_buffer));
                } else {
                    PLAYER_DOUBLE(175) -= special_cost;
                    if (game_random() < 0.02) cheated = 1;
                    else {
                        PLAYER_WORD(268) = 1;
                        prfmsg(75);
                    }
                }
            } else print_game_message(((char *)"Sorry, this merchant doesn't have that."));
        }
        if (cheated) {
            print_game_message(((char *)"The merchant stole your money!"));
            move_current_player(PLAYER_DOUBLE(199) - PLAYER_DOUBLE(199) / 10.0,
                          PLAYER_DOUBLE(207) - PLAYER_DOUBLE(207) / 10.0, 0);
        }
    }
}

/* 3:1E34  (part02[__BORLANDC__=1024]) */
/*
 * Leave the trading post and return to the surrounding world.
 */
void far _loadds command_leave_shop(void)
{
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(258) == 6) {
        print_game_message(((char *)"You leave the trading post in search of..."));
        change_play_state(2);
        move_current_player(0.0, 0.0, 2);
        show_surroundings();
    } else print_game_message(((char *)"You're not at a trading post!"));
}

/* 3:1EB0  (part02[__BORLANDC__=1024]) */
/*
 * Replace the message of the day with the user's text.
 */
void far _loadds command_motd(void)
{
    FILE *file;
    outprf(usrnum);
    clrprf();
    if (margc == 1)
        prfmsg(66);
    else {
        file = fopen(((char *)"motd"), ((char *)"w"));
        rstrin();
        fprintf(file, ((char *)"%s"), margv[1]);
        fclose(file);
        prfmsg(67);
    }
}

/* 3:1F35  (part02[__BORLANDC__=1024]) */
/*
 * Handle the sysop's healing, reset and crown commands.
 */
void far _loadds command_sysop(void)
{
    outprf(usrnum);
    clrprf();
    if (margc > 1) {
        if (sameas(margv[1], ((char *)"heal"))) {
            PLAYER_DOUBLE(95) = PLAYER_DOUBLE(103);
            PLAYER_DOUBLE(167) = PLAYER_DOUBLE(191) = 0.0;
            print_game_message(((char *)"Boy, that felt good!"));
        } else if (sameas(margv[1], ((char *)"reset")))
            reset_world_notices();
        else if (sameas(margv[1], ((char *)"crown")))
            ++PLAYER_WORD(248);
        else prfmsg(39);
    } else prfmsg(39);
}

/* 3:2033  (part02[__BORLANDC__=1024]) */
/*
 * Print the high-score heading and the leading characters.
 */
void far _loadds command_scores(void)
{
    outprf(usrnum);
    clrprf();
    prfmsg(8);
    show_high_scores();
}

/* 3:205D  (part02[__BORLANDC__=1024]) */
/*
 * Let the king withdraw the accumulated gold taxes.
 */
void far _loadds command_collect(void)
{
    FILE *file;
    double amount;
    double zero;
    outprf(usrnum);
    clrprf();
    if (PLAYER_WORD(244) == 1) {
        if ((file = fopen(((char *)"gold"), ((char *)"r+"))) != 0) {
            fread(&amount, 8, 1, file);
            fseek(file, 0L, 0);
            zero = 0.0;
            fwrite(&zero, 8, 1, file);
            fclose(file);
        }
        sprintf(message_buffer, ((char *)"You have collected %.0f in gold."), amount);
        PLAYER_DOUBLE(175) += floor(amount);
        print_game_message(spr(((char *)"%s"), message_buffer));
    } else print_game_message(((char *)"You need to be the KING before you can collect taxes"));
}

/* end of the macros of part02[__BORLANDC__=1024] */
#undef PLAYER_FORMAT
#undef PROMPT_FORMAT
#undef PLAYER_WORD
#undef PLAYER_DOUBLE
#undef SCAN_WORD
#undef SCAN_DOUBLE
#undef HELP_TABLE

/* 3:217F  (part03[__BORLANDC__=1024]) */
/*
 * Schedule the king's gift of gold to another active character.
 */
void far _loadds command_bestow(void)
{
    register int index;
    double amount;
    outprf(usrnum);
    clrprf();
    if (((ew_current__p03a)current_player)->privilege == 1) {
        if (margc != 3) {
            show_command_help();
        } else {
            amount = atol(margv[1]);
            if (((ew_current__p03a)current_player)->gold < amount || amount < 0)
                print_game_message((char *)"You don't have that amount to bestow!");
            else if ((index = find_active_player(margv[2])) > -1) {
                volatile int offset;
                ((p03a_EW_PLAYER *)((char *)((ew_players__p03a)game_players) +
                    (offset = index * sizeof(p03a_EW_PLAYER))))->command = 4;
                print_game_message((char *)spr("Gold bestowed to %s!", ((p03a_EW_PLAYER *)((char *)((ew_players__p03a)game_players) + offset))->name));
                ((ew_current__p03a)current_player)->gold -= amount;
                ((ew_players__p03a)game_players)[index].bestowed_gold = amount;
            } else
                print_game_message((char *)"That user isn't in the game...");
        }
    } else
        print_game_message((char *)"You need to be the KING before you do that!");
}

/* 3:22F1  (part03[__BORLANDC__=1024]) */
/*
 * Schedule a Valar healing for the named active character.
 */
void far _loadds command_heal(void)
{
    int index;
    outprf(usrnum);
    clrprf();
    if ((((ew_current__p03a)current_player)->privilege >= 2 || hasmkey(2)) && margc > 1) {
        if ((index = find_active_player(margv[1])) > -1) {
            ((ew_players__p03a)game_players)[index].command = 9;
            print_game_message((char *)"Player healed!");
        } else
            print_game_message((char *)"That user isn't in the game...");
    } else
        show_command_help();
}

/* 3:2390  (part03[__BORLANDC__=1024]) */
/*
 * Find a playing character by its displayed name.
 */
int far _loadds find_active_player(char *name)
{
    register int index;
    register int found = -1;
    p03a_EW_PLAYER *player = ((ew_players__p03a)game_players);
    for (index = 0; index < nterms; ++player, ++index) {
        if (sameas(name, player->name) && (player->flags & 2L)) {
            found = index;
            index = nterms;
        }
    }
    return found;
}

/* 3:2407  (part03[__BORLANDC__=1024]) */
/*
 * Display the current state of the realm.
 */
void far _loadds command_status(void)
{
    show_game_status();
}

/* 3:2414  (part03[__BORLANDC__=1024]) */
/*
 * Use the palantir to estimate the distance to the Grail.
 */
void far _loadds command_seek(void)
{
    double distance;
    if (margc == 2 && sameas(margv[1], "grail")) {
        if (((ew_current__p03a)current_player)->palantir || hasmkey(2)) {
            fseek(void_file, 0L, 0);
            fread(&grail_location, 18, 1, void_file);
            distance = world_distance(((ew_current__p03a)current_player)->x, grail_location.x,
                                   ((ew_current__p03a)current_player)->y, grail_location.y);
            distance += floor(game_random() * (distance / 5.0)
                                  + (-distance / 10.0));
            sprintf(message_buffer, "The palantir says the Grail is about %.0f away.", distance);
            print_game_message((char *)spr("%s", message_buffer));
        } else
            print_game_message((char *)"You need a palantir to seek the Grail.");
    } else
        show_command_help();
}

/* 3:2599  (part03[__BORLANDC__=1024]) */
/*
 * Schedule the king's transport order for another character.
 */
void far _loadds command_transport(void)
{
    int index;
    outprf(usrnum);
    clrprf();
    if ((((ew_current__p03a)current_player)->privilege == 1 || hasmkey(2)) && margc > 1) {
        if ((index = find_active_player(margv[1])) > -1) {
            ((ew_players__p03a)game_players)[index].command = 3;
            print_game_message((char *)"Player transported!");
        } else
            print_game_message((char *)"That user isn't in the game...");
    } else
        show_command_help();
}

/* 3:2637  (part03[__BORLANDC__=1024]) */
/*
 * Schedule the king's curse for another character.
 */
void far _loadds command_curse(void)
{
    int index;
    outprf(usrnum);
    clrprf();
    if ((((ew_current__p03a)current_player)->privilege == 1 || hasmkey(2)) && margc > 1) {
        if ((index = find_active_player(margv[1])) > -1) {
            ((ew_players__p03a)game_players)[index].command = 5;
            print_game_message((char *)"Player cursed!");
        } else
            print_game_message((char *)"That user isn't in the game...");
    } else
        show_command_help();
}

/* 3:26D5  (part03[__BORLANDC__=1024]) */
/*
 * Schedule a blessing for the named active character.
 */
void far _loadds command_bless(void)
{
    int index;
    outprf(usrnum);
    clrprf();
    if ((((ew_current__p03a)current_player)->privilege >= 2 || hasmkey(2)) && margc > 1) {
        if ((index = find_active_player(margv[1])) > -1) {
            ((ew_players__p03a)game_players)[index].command = 7;
            print_game_message((char *)"Player blessed!");
        } else
            print_game_message((char *)"That user isn't in the game...");
    } else
        show_command_help();
}

typedef char assert_e3_player_size[sizeof(p03a_EW_PLAYER) == 400 ? 1 : -1];
typedef char assert_e3_world_size[sizeof(p03a_EW_WORLD) == 18 ? 1 : -1];
