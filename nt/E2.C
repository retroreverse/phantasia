/* E2.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"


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



typedef struct { char bytes /* +0x00 */[128]; } p01a_MonsterImage;



















void far _loadds phantasia_midnight(void);
void far _loadds show_menu(int state);
void far _loadds show_race_menu(void);
int far _loadds check_menu_range(int minimum, int maximum, int value);
int far _loadds answer_is_yes(void);
p01a_PhantasiaCommand * far _loadds find_command(char *name,
                                         p01a_PhantasiaCommand *table, int count);
void far _loadds command_stats(void);
int far _loadds phantasia_logon(void);
void delete_character(char *key);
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
void delete_character(char *key);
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
typedef struct {
    char reserved_00 /* +0x00 */[30];
    char name /* +0x1E */[21];
    unsigned long flags /* +0x33 */;
    double score /* +0x37 */;
    double level /* +0x3F */;
    char reserved_47 /* +0x47 */[173];
    short rank /* +0xF4 */;
    char reserved_f6 /* +0xF6 */[154];
} p01a_CharacterStanding;






















void far _loadds show_game_status(void);
typedef struct { double base /* +0x00 */, range /* +0x08 */, reserved /* +0x10 */; } p01a_RaceStatRoll;
typedef struct {
    double brains_per_level /* +0x00 */, mana_per_level /* +0x08 */, poison_factor /* +0x10 */, carrying_capacity /* +0x18 */;
    short ring_duration /* +0x20 */;
    p01a_RaceStatRoll stat /* +0x22 */[6];
} p01a_RaceTemplate;

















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
extern struct module phantasia_module;
extern HMCVFILE phantasia_messages;
extern int demo_mode;
extern int phantasia_module_id;
extern p01a_RaceTemplate far race_templates[];
extern char far message_buffer[];
extern void * far high_scores_database;
extern void * far players_database;
extern FILE * far void_file;
extern FILE * far unused_game_file;
extern FILE * far monsters_file;
extern void * far active_monsters;
extern p01a_MonsterImage * far monster_templates;
extern p01a_CharacterRecord * far game_players;
extern p01a_CharacterRecord * far current_player;

/* macros of part01[__BORLANDC__=1024] */
#define PART01_SCORE_BUFFER message_buffer
#define PART01_STAT(offset) (*(double *)((char *)current_player + (offset)))

/* 2:0000  (part01[__BORLANDC__=1024]) */
/*
 * Open the Phantasia files, allocate the game tables and register our callbacks.
 */
void far _loadds phantasia_init(void)
{
    stzcpy(phantasia_module.descrp, gmdnam("EWEPNT.MDF"), 25);
    phantasia_module_id = register_module(&phantasia_module);
    phantasia_messages = opnmsg("EWEPNT.MCV");
    high_scores_database = opnbtv("EWEPNTHG.DAT", 100);
    players_database = opnbtv("EWEPNTPL.DAT", 400);
    game_players = alczer(nterms * 400);
    monster_templates = alczer(12800);
    active_monsters = alczer((nterms > 100 ? nterms : 100) * 128);
    load_world_files();
    start_game_timers();
    if (!sameas(stgopt(1), module_registration()))
        demo_mode = 1;
    else
        demo_mode = 0;
    shocst(spr("Phantasia%s Active", demo_mode ? " DEMO" : ""), "Copyright (c) 1995 Ewe-Nique Creations");
}

/* 2:013D  (part01[__BORLANDC__=1024]) */
/*
 * Show the Phantasia logon announcement.
 */
int far _loadds phantasia_logon(void)
{
    setmbk(phantasia_messages);
    prfmsg(5);
    outprf(usrnum);
    return 0;
}

/* 2:016F  (part01[__BORLANDC__=1024]) */
/*
 * Handle entry, character creation and commands for this user.
 * The demo access expression keeps the original logical-not precedence (sic).
 */
int far _loadds phantasia_input(void)
{
    int invalid = 0;
    int i;
    double temp;
    if (demo_mode && (!(usaptr->flags & HASMST))) {
        prf("Sorry, only users with the MASTER key can enter here...\r");
        return 0;
    }
    setbtv(players_database);
    setmbk(phantasia_messages);
    current_player = game_players + usrnum;
    switch (usrptr->substt) {
    case 0:
        show_entry_menu();
        break;
    case 6:
        do {
            bgncnc();
            switch (cncchr()) {
            case 'E':
                prf("\033[0m\033[2J");
                if (current_player->flags & 1L) {
                    prfmsg(16);
                    outprf(usrnum);
                    clrprf();
                    enter_world();
                } else if (obtbtv(current_player, usaptr->userid, 0, 5)) {
                    current_player->flags |= 1L;
                    prfmsg(16);
                    outprf(usrnum);
                    clrprf();
                    enter_world();
                } else {
                    init_character(current_player);
                    btumil(usrnum, 20);
                    show_menu(11);
                    show_race_menu();
                    break;
                }
                btupmt(usrnum, '>');
                break;
            case 'N':
                prfmsg(10);
                prfmsg(7);
                break;
            case 'H':
                prf("\033[0m\033[2J");
                prfmsg(8);
                show_high_scores();
                prfmsg(7);
                break;
            case 'Y':
                prfmsg(9);
                prfmsg(7);
                break;
            case 'U':
                prf("\033[0m\033[2J");
                listing("EWEPNT.DOC", enter_phantasia);
                break;
            case 'X':
                prf("\033[0m\033[2J");
                return 0;
            default:
                show_entry_menu();
                break;
            }
        } while (!endcnc());
        break;
    case 11:
        *(unsigned char *)((char *)current_player + 243) =
            (unsigned char)(atol(margv[0]) - 1);
        if (hasmkey(2)) {
            if (check_menu_range(1, 7, *(unsigned char *)((char *)current_player + 243) + 1)) {
                show_menu(14);
                roll_character();
            } else
                show_race_menu();
        } else {
            if (check_menu_range(1, 6, *(unsigned char *)((char *)current_player + 243) + 1)) {
                show_menu(14);
                roll_character();
            } else
                show_race_menu();
        }
        break;
    case 14:
        if (answer_is_yes())
            show_menu(18);
        else
            roll_character();
        break;
    case 18:
        btumil(usrnum, 127);
        rstrin();
        strlwr(margv[0]);
        *margv[0] = toupper(*margv[0]);
        i = strlen(margv[0]);
        if (pfnlvl > 0) {
            prfmsg(19);
            outprf(usrnum);
            break;
        }
        if (margc != 1)
            invalid = 1;
        else {
            int j;
            for (j = 0; j < i; j++) {
                if (digalw ? !isalnum((unsigned char)margv[0][j])
                           : !isalpha((unsigned char)margv[0][j])) {
                    invalid = 1;
                    break;
                }
            }
        }
        if (invalid || i < 3 || i > 20) {
            prfmsg(20);
            prfmsg(22);
            break;
        }
        if ((sameas(margv[0], "Sysop") && !sameas(usaptr->userid, "Sysop")) ||
            qrybtv(margv[0], 1, 55)) {
            prfmsg(21);
            prfmsg(22);
            break;
        }
        strcpy((char *)current_player, usaptr->userid);
        strcpy(current_player->name, margv[0]);
        insbtv(current_player);
        prfmsg(23, margv[0]);
        btupmt(usrnum, '>');
        prfmsg(15);
        outprf(usrnum);
        clrprf();
        enter_world();
        break;
    case 2:
        for (i = 0; i < 20; i++) {
            prf("\033[%d;%dH", i + 5, 1);
            prf("\033[K");
        }
        prf("\033[%d;%dH", 6, 1);
        if (*(short *)((char *)current_player + 256) != 19) {
            (*(short *)((char *)current_player + 256))++;
            dispatch_command();
            if (*(double *)((char *)current_player + 95) > 0.0) {
                update_character();
                if (*(short *)((char *)current_player + 0x122) &&
                    !*(short *)((char *)current_player + 0xf8) &&
                    *(short *)((char *)current_player + 244) != 1) {
                    print_game_message("You're not allowed in the Lord's Chamber without a crown.");
                    move_current_player(0.0, 0.0, 2);
                    show_surroundings();
                }
                if (*(short *)((char *)current_player + 258) != 3) {
                    if ((temp = fabs(*(double *)((char *)current_player + 199))) ==
                        fabs(*(double *)((char *)current_player + 0xcf)) &&
                        !*(short *)((char *)current_player + 290)) {
                        temp = sqrt(temp / 100.0);
                        if (floor(temp) == temp)
                            enter_trading_post();
                    }
                }
                if (*(short *)((char *)current_player + 258) == 3) {
                    if (*(double *)((char *)current_player + 151) > 3.0)
                        *(double *)((char *)current_player + 151) -= 3.0;
                    else
                        change_play_state(2);
                }
                if (*(short *)((char *)current_player + 290))
                    claim_throne();
            }
        } else {
            prfmsg(69);
        }
        if (toupper(*margv[0]) != 'X' && *(short *)((char *)current_player + 0x102) == 2) {
            show_status_panel();
            prf("\033[0;1;36m");
        }
        break;
    }
    outprf(usrnum);
    return 1;
}

/* 2:0966  (part01[__BORLANDC__=1024]) */
/*
 * Save an active character when its user disconnects.
 */
void far _loadds phantasia_hangup(void)
{
    current_player = game_players + usrnum;
    if (current_player->flags & 2L) {
        prfmsg(64, current_player->name);
        broadcast_here();
        current_player->flags &= ~2L;
        setbtv(players_database);
        if (obtbtv(0, usaptr->userid, 0, 5))
            updbtv(current_player);
    }
    setmem(current_player, 400, 0);
}

/* 2:0A56  (part01[__BORLANDC__=1024]) */
/*
 * Leave the midnight callback empty.
 */
void far _loadds phantasia_midnight(void)
{
}

/* 2:0A5E  (part01[__BORLANDC__=1024]) */
/*
 * Remove the character belonging to a deleted account.
 */
void delete_character(char *key)
{
    setbtv(players_database);
    if (obtbtv(0, key, 0, 5))
        delbtv();
}

/* 2:0AA0  (part01[__BORLANDC__=1024]) */
/*
 * Close the game files and message catalog at shutdown.
 */
void far _loadds phantasia_shutdown(void)
{
    if (unused_game_file) fclose(unused_game_file);
    if (void_file) fclose(void_file);
    clsmsg(phantasia_messages);
    clsbtv(players_database);
    clsbtv(high_scores_database);
}

/* 2:0B14  (part01[__BORLANDC__=1024]) */
/*
 * Select a module substate and print its catalog message.
 */
void far _loadds show_menu(int state)
{
    prfmsg(usrptr->substt = state);
}

/* 2:0B38  (part01[__BORLANDC__=1024]) */
/*
 * Offer the race choices allowed by the user's access key.
 */
void far _loadds show_race_menu(void)
{
    if (hasmkey(2))
        prfmsg(13);
    else
        prfmsg(12);
}

/* 2:0B58  (part01[__BORLANDC__=1024]) */
/*
 * Roll a race's starting statistics and offer the result for acceptance.
 */
void far _loadds roll_character(void)
{
    p01a_RaceTemplate *template = race_templates +
        *(unsigned char *)((char *)current_player + 243);
    PART01_STAT(119) = floor(template->stat[0].base + template->stat[0].range * game_random());
    PART01_STAT(71) = floor(template->stat[1].base + template->stat[1].range * game_random());
    PART01_STAT(151) = floor(template->stat[2].base + template->stat[2].range * game_random());
    PART01_STAT(103) = PART01_STAT(95) = floor(template->stat[3].base + template->stat[3].range * game_random());
    PART01_STAT(159) = floor(template->stat[4].base + template->stat[4].range * game_random());
    PART01_STAT(143) = floor(template->stat[5].base + template->stat[5].range * game_random());
    if (*(unsigned char *)((char *)current_player + 243) == 4)
        PART01_STAT(55) = floor(600.0 + 200.0 * game_random());
    sprintf(message_buffer, "Strength    :  %2.0f  Quickness:  %2.0f  Mana       :  %2.0f", PART01_STAT(71), PART01_STAT(119), PART01_STAT(151));
    prf("\r%s\r", message_buffer);
    sprintf(message_buffer, "Energy Level:  %2.0f  Brains   :  %2.0f  Magic Level:  %2.0f", PART01_STAT(95), PART01_STAT(159), PART01_STAT(143));
    prf("%s\r\r", message_buffer);
    prf("Press 'Y' to accept these stats or [ENTER] to reroll: ");
}

/* 2:0E11  (part01[__BORLANDC__=1024]) */
/*
 * Reject a menu choice outside the inclusive bounds.
 */
int far _loadds check_menu_range(int minimum, int maximum, int value)
{
    return value < minimum || value > maximum ? (prfmsg(17), 0) : 1;
}

/* 2:0E39  (part01[__BORLANDC__=1024]) */
/*
 * Accept a single affirmative answer.
 */
int far _loadds answer_is_yes(void)
{
    return margc > 1 ? 0 : (toupper(*margv[0]) == 'Y' ? 1 : 0);
}

/* 2:0E74  (part01[__BORLANDC__=1024]) */
/*
 * Load the monster templates, seed the game rolls and open the void file.
 */
void far _loadds load_world_files(void)
{
    p01a_MonsterImage record;
    int index;
    if ((monsters_file = fopen("monsters", "rb")) == 0)
        catastro("PHANT: Cannot open %s!", "monsters");
    else {
        fseek(monsters_file, 0L, 0);
        index = 0;
        while (fread(&record, 128, 1, monsters_file) == 1)
            monster_templates[index++] = record;
        fclose(monsters_file);
    }
    srand((unsigned)time(0));
    if ((void_file = fopen("void", "r+")) == 0)
        catastro("PHANT: Cannot open %s!", "void");
}

/* 2:0F82  (part01[__BORLANDC__=1024]) */
/*
 * Announce the character, restore its play state and draw the game screen.
 */
void far _loadds enter_world(void)
{
    prfmsg(62, current_player->name);
    broadcast_world();
    change_play_state(2);
    usrptr->substt = 2;
    current_player->flags |= 2L;
    arrive_at(current_player, ((p01a_CharacterPosition *)current_player)->x,
                 ((p01a_CharacterPosition *)current_player)->y, "appeared in a flash");
    update_character();
    save_character();
    prf("\033[2J");
    show_status_panel();
}

/* 2:1043  (part01[__BORLANDC__=1024]) */
/*
 * Attach this user to Phantasia and display the entry menu.
 */
void far _loadds enter_phantasia(void)
{
    usrptr->state = phantasia_module_id;
    show_entry_menu();
}

/* 2:1061  (part01[__BORLANDC__=1024]) */
/*
 * Report the ruler, Valar, council, leading characters and latest death.
 */
void far _loadds show_game_status(void)
{
    FILE *file;
    double best, second, best_level, second_level;
    char best_name[22], second_name[22];
    p01a_CharacterStanding record;
    int listed = 0;
    int featured = 0;
    strcpy(best_name, "Nobody");
    strcpy(second_name, "Nobody");
    best = 0.0;
    outprf(usrnum);
    clrprf();
    prf("%sGame Status:\r", "\033[1;37m");
    if ((file = fopen("motd", "r")) != 0) {
        if (fgets(PART01_SCORE_BUFFER, 1024, file))
            prf("%sMessage of the day:\r%s%s\r", "\033[1;33m", "\033[1;36m",
                center_game_text(PART01_SCORE_BUFFER, 79));
        fclose(file);
    }
    setbtv(players_database);
    if (obtbtv(&record, 0, 0, 12)) {
        do {
            gabbtv(&record, absbtv(), 0);
            if (record.rank == 1) {
                sprintf(PART01_SCORE_BUFFER, "%sThe present ruler is %s", "\033[1;37m", record.name);
                prf("%s%s\r", "\033[1;37m", PART01_SCORE_BUFFER);
                featured = 1;
                break;
            }
        } while (qnpbtv(56));
        if (!featured)
            prf("%s%s\r", "\033[1;37m", "There is no ruler at this time.");
    }
    if (obtbtv(&record, 0, 0, 12)) {
        do {
            gabbtv(&record, absbtv(), 0);
            if (record.rank == 3) {
                sprintf(PART01_SCORE_BUFFER, "%sThe Valar is %s (%s)", "\033[1;34m", record.name, &record);
                prf("%s", PART01_SCORE_BUFFER);
                break;
            }
        } while (qnpbtv(56));
    }
    if (obtbtv(&record, 0, 0, 12)) {
        do {
            gabbtv(&record, absbtv(), 0);
            if (record.rank == 2) {
                if (!listed) {
                    prf("%s%s\r", "\033[1;33m", "Council of the Wise:");
                    listed = 1;
                }
                sprintf(PART01_SCORE_BUFFER, "%s (%s)", record.name, &record);
                prf("%s%s\r", "\033[1;37m", PART01_SCORE_BUFFER);
            }
        } while (qnpbtv(56));
    }
    second_name[0] = best_name[0] = 0;
    best = 0.0;
    second_level = best_level = 0.0;
    if (obtbtv(&record, 0, 0, 12)) {
        do {
            gabbtv(&record, absbtv(), 0);
            if (record.score > best && record.rank <= 1) {
                second = best;
                best = record.score;
                second_level = best_level;
                best_level = record.level;
                strcpy(second_name, best_name);
                strcpy(best_name, record.name);
            } else if (record.score > second && record.rank <= 1) {
                second = record.score;
                second_level = record.level;
                strcpy(second_name, record.name);
            }
        } while (qnpbtv(56));
    }
    if (!sameas(best_name, "Nobody")) {
        sprintf(PART01_SCORE_BUFFER, "Highest characters are %s level %.0f and %s level %.0f", best_name, best_level, second_name, second_level);
        prf("%s%s\r", "\033[1;36m", PART01_SCORE_BUFFER);
    }
    if ((file = fopen("lastdead", "r")) != 0) {
        if (fgets(PART01_SCORE_BUFFER, 1024, file)) {
            prf("%s%s", "\033[1;31m", "The last character to die was ");
            prf("%s%s\r", "\033[1;31m", PART01_SCORE_BUFFER);
        }
        fclose(file);
    }
}

/* 2:14AF  (part01[__BORLANDC__=1024]) */
/*
 * Display the Phantasia entry menu using our message catalog.
 */
void far _loadds show_entry_menu(void)
{
    setmbk(phantasia_messages);
    show_menu(6);
    rstmbk();
}

/* data segment 7, offset 0000 */
struct module phantasia_module = {
  "", phantasia_logon, phantasia_input, dfsthn,
  NULL, NULL, phantasia_hangup, phantasia_midnight, delete_character, phantasia_shutdown
};

/* data segment 7, offset 003D */
HMCVFILE phantasia_messages = NULL;

/* data segment 7, offset 0041 */
int demo_mode = 0;

/* data segment 7, offset 0043 */
int phantasia_module_id = 0;

typedef char assert_e2_char_size[sizeof(p01a_CharacterRecord) == 400 ? 1 : -1];
typedef char assert_e2_mon_size[sizeof(p01a_MonsterImage) == 128 ? 1 : -1];
typedef char assert_e2_race_size[sizeof(p01a_RaceTemplate) == 178 ? 1 : -1];
