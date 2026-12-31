/* D09.C: Worldgroup 3.x NT port of Phantasia (EWEPNT.DLL). */
#include "phant_nt.h"

typedef struct { double base /* +0x00 */; double range /* +0x08 */; double reserved /* +0x10 */; } RaceStatRoll;
typedef struct {
    double brains_per_level /* +0x00 */;
    double mana_per_level /* +0x08 */;
    double poison_factor /* +0x10 */;
    double carrying_capacity /* +0x18 */;
    short ring_duration /* +0x20 */;
    RaceStatRoll stat /* +0x22 */[6];
} RaceTemplate;
struct shop_entry { char far *name /* +0x00 */; double price /* +0x04 */; };
typedef struct { double x /* +0x00 */; double y /* +0x08 */; short state /* +0x10 */; } EW_WORLD;
extern RaceTemplate race_templates[7];
extern struct shop_entry shop_inventory[7];
extern char illegal_command_text[17];
extern char too_far_text[9];
extern char illegal_spell_text[15];
extern char not_enough_mana_text[33];
extern char already_better_text[39];
extern char no_improvement_text[45];
extern int help_message;
extern char message_buffer[1024];
extern void far *high_scores_database;
extern void far *players_database;
extern void far *void_file;
extern void far *unused_game_file;
extern void far *monsters_file;
extern EW_WORLD grail_location;
extern char far *current_monster;
extern void far *active_monsters;
extern void far *monster_templates;
extern void far *scan_player;
extern void far *game_players;
extern unsigned char unused_player_slot[4];
extern void far *current_player;
extern char shop_mana_name[5];
extern char shop_shield_name[7];
extern char shop_book_name[5];
extern char shop_sword_name[6];
extern char shop_charm_name[6];
extern char shop_quicksilver_name[12];
extern char shop_blessing_name[9];

RaceTemplate race_templates[7] = {
  {
    15.0, 200.0, 18.0, 175.0, 10,
    {
    { 30.0, 6.0, 0.0 }, { 10.0, 6.0, 2.0 }, { 50.0, 51.0, 75.0 }, { 30.0, 16.0, 20.0 },
    { 60.0, 26.0, 6.0 }, { 5.0, 5.0, 2.75 }
  }
  },
  {
    10.0, 110.0, 15.0, 220.0, 20,
    {
    { 30.0, 6.0, 0.0 }, { 40.0, 16.0, 3.0 }, { 30.0, 21.0, 40.0 }, { 45.0, 26.0, 30.0 },
    { 25.0, 21.0, 3.0 }, { 3.0, 4.0, 1.5 }
  }
  },
  {
    12.0, 150.0, 17.0, 190.0, 13,
    {
    { 32.0, 7.0, 0.0 }, { 35.0, 11.0, 2.5 }, { 45.0, 46.0, 65.0 }, { 30.0, 21.0, 25.0 },
    { 40.0, 26.0, 4.0 }, { 4.0, 4.0, 2.0 }
  }
  },
  {
    7.0, 80.0, 13.0, 255.0, 25,
    {
    { 25.0, 6.0, 0.0 }, { 50.0, 21.0, 5.0 }, { 25.0, 21.0, 30.0 }, { 60.0, 41.0, 35.0 },
    { 20.0, 21.0, 2.5 }, { 2.0, 4.0, 1.0 }
  }
  },
  {
    11.0, 80.0, 10.0, 125.0, 40,
    {
    { 34.0, 0.0, 0.0 }, { 20.0, 6.0, 2.0 }, { 25.0, 21.0, 30.0 }, { 55.0, 36.0, 30.0 },
    { 40.0, 36.0, 4.5 }, { 1.0, 4.0, 1.0 }
  }
  },
  {
    9.0, 90.0, 16.0, 160.0, 20,
    {
    { 27.0, 0.0, 0.0 }, { 25.0, 0.0, 0.0 }, { 100.0, 0.0, 0.0 }, { 35.0, 0.0, 0.0 },
    { 25.0, 0.0, 0.0 }, { 2.0, 0.0, 0.0 }
  }
  },
  {
    15.0, 200.0, 10.0, 225.0, 40,
    {
    { 38.0, 0.0, 0.0 }, { 65.0, 0.0, 5.0 }, { 100.0, 0.0, 75.0 }, { 80.0, 0.0, 35.0 },
    { 85.0, 0.0, 6.0 }, { 9.0, 0.0, 2.75 }
  }
  }
};
struct shop_entry shop_inventory[7] = {
  { shop_mana_name, 1.0 },
  { shop_shield_name, 5.0 },
  { shop_book_name, 200.0 },
  { shop_sword_name, 500.0 },
  { shop_charm_name, 1000.0 },
  { shop_quicksilver_name, 2500.0 },
  { shop_blessing_name, 1000.0 }
};
char illegal_command_text[] = "Illegal command.";
char too_far_text[] = "Too far.";
char illegal_spell_text[] = "Illegal spell.";
char not_enough_mana_text[] = "Not enought mana for that spell.";
char already_better_text[] = "But you already have something better.";
char no_improvement_text[] = "That's no better than what you already have.";
int help_message = 0;
char message_buffer[1024] = {0};
void far *high_scores_database = 0;
void far *players_database = 0;
void far *void_file = 0;
void far *unused_game_file = 0;
void far *monsters_file = 0;
EW_WORLD grail_location = {0};
char far *current_monster = 0;
void far *active_monsters = 0;
void far *monster_templates = 0;
void far *scan_player = 0;
void far *game_players = 0;
unsigned char unused_player_slot[4] = {0};
void far *current_player = 0;
char shop_mana_name[] = "Mana";
char shop_shield_name[] = "Shield";
char shop_book_name[] = "Book";
char shop_sword_name[] = "Sword";
char shop_charm_name[] = "Charm";
char shop_quicksilver_name[] = "Quicksilver";
char shop_blessing_name[] = "Blessing";

typedef char assert_d09_race_size[sizeof(RaceTemplate) == 178 ? 1 : -1];
typedef char assert_d09_world_size[sizeof(EW_WORLD) == 18 ? 1 : -1];
