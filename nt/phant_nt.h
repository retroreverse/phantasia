/* Worldgroup 3.x NT shared header for Phantasia (EWEPNT.DLL). */
#ifndef PHANT_NT_H
#define PHANT_NT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mem.h>

#include "gcomm.h"
#include "majorbbs.h"
#include "brkthu.h"
#include "dfaapi.h"
#include "filexfer.h"
#include "mcvapi.h"
#include "usracc.h"

#ifndef _loadds
#define _loadds
#endif

/* Legacy DOS Btrieve -> Worldgroup 3.x NT DFA wrappers (wg3_compat.c) */
DFAFILE *opnbtv(char *fn, int sz);
DFAFILE *omdbtv(char *fn, int sz, int mode);
void setbtv(DFAFILE *fp);
void rstbtv(void);
long absbtv(void);
int aabbtv(void *buf, long pos, int key);
void updbtv(void *buf);
void insbtv(void *buf);
void delbtv(void);
void clsbtv(DFAFILE *fp);
int obtbtv(void *recptr, void *key, int keynum, int obtopt);
int qrybtv(void *key, int keynum, int qryopt);
int qnpbtv(int getopt);
void gcrbtv(void *buf, int knum);
void gabbtv(void *buf, long pos, int key);

/* Cross-unit Phantasia functions */
void phantasia_init(void);
int phantasia_logon(void);
int phantasia_input(void);
void phantasia_hangup(void);
void phantasia_midnight(void);
void delete_character(char *key);
void phantasia_shutdown(void);
void show_menu(int state);
void show_race_menu(void);
void roll_character(void);
int check_menu_range(int minimum, int maximum, int value);
int answer_is_yes(void);
void load_world_files(void);
void enter_world(void);
void enter_phantasia(void);
void show_game_status(void);
void show_entry_menu(void);

void dispatch_command(void);
void leave_world(void);
void command_stats(void);
void command_north(void);
void command_south(void);
void command_east(void);
void command_west(void);
void travel_to(double x, double y, char *first, char *second);
void announce_departure(char *player, char *text);
void arrive_at(char *player, double x, double y, char *text);
void command_look(void);
void show_nearby_players(void);
void command_fight(void);
void command_rest(void);
void command_who(void);
void command_help(void);
void command_suicide(void);
void command_hunt(void);
void command_cast(void);
void command_cloak(void);
void command_say(void);
void command_announce(void);
void reset_world_notices(void);
void command_move(void);
void command_buy(void);
void command_leave_shop(void);
void command_motd(void);
void command_sysop(void);
void command_scores(void);
void command_collect(void);
void command_bestow(void);
void command_heal(void);
int find_active_player(char *name);
void command_status(void);
void command_seek(void);
void command_transport(void);
void command_curse(void);
void command_bless(void);

void init_character(void *player);
double game_random(void);
void show_status_panel(void);
void show_character_stats(void);
char *character_status(void *player);
void move_current_player(double x, double y, int mode);
void move_player(void *player, double x, double y, int mode);
double world_distance(double x1, double x2, double y1, double y2);
void update_character(void);
void advance_level(void);
double experience_level(double value);
void character_death(char *reason);
void broadcast_here(void);
void broadcast_world(void);
char *character_title(void *player, int alternate);
void describe_location(void *player, int detailed);
void random_world_event(void);
void award_treasure(double gold, double gems);
void change_play_state(int state);
void recover_character(int mode);
void list_players(void);
void save_character(void);
void update_high_score(void);
void show_high_scores(void);
void enter_trading_post(void);
void claim_throne(void);
void show_command_help(void);
void print_game_message(char *text);
void show_surroundings(void);

void monster_encounter(int monster);
int choose_monster(void);
void monster_attack(void);
void end_encounter(void);
void damage_monster(double hits);
void prepare_monster(int monster);
void copy_monster_name(void);
void find_treasure(void);
void survive_curse(void);
void scramble_stats(void);

void player_attack(int n);
void melee_attack(void);
void skirmish_attack(void);
void evade_monster(void);
void unused_combat_action(void);
void nick_monster(void);
void outwit_monster(void);
void use_combat_ring(void);
void cast_combat_spell(int n);

char *wrap_game_text(char *s, unsigned width);
int next_word_length(unsigned char *s);
char *center_game_text(char *s, unsigned width);

void start_game_timers(void);
void reset_idle_counters(void);
void process_player_events(void);

char *module_registration(void);
char *format_registration(long n);

/* Pack all Phantasia on-disk / binary structs to 1-byte alignment to match DOS layouts. */
#pragma pack(push, 1)

#endif /* PHANT_NT_H */
