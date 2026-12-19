#pragma once

#include <string>
#include <ncurses.h>
#include "maps.h"
#include "character.h"
#include "player_vars.h"
#include "abilities.h"
#include "enemy.h"
#include <cmath>
using namespace std;

#define GAME_WIDTH 48
#define GAME_HEIGHT 24

#define TEXTBOX_WIDTH 48
#define TEXTBOX_HEIGHT 5

#define ITEM_WIDTH 20
#define ITEM_HEIGHT 18

#define PARTY_WIDTH 20
#define PARTY_HEIGHT 10

#define QUESTS_WIDTH 24
#define QUESTS_HEIGHT 13

#define STATUS_WIDTH 21
#define STATUS_HEIGHT 22

#define BATTLE_ACTION_WIDTH 22
#define BATTLE_ACTION_HEIGHT 8



#define MAP_H 10
#define MAP_W 10

typedef struct {
    int x, y;
    int dir;
} Player;


inline string titolo = "Textbox";
inline string titolo2 = "Items";
inline string titolo3 = "Party";
inline string titolo4 = "Quests";

inline int page_offset = 1;
inline int item_per_page = 8;
inline int max_item_page;
inline int selected = -1;
inline int selected_member = -1;
inline int selected_equip_slot = -1;
inline int selected_equip = -1;
inline int max_equip = 0;
inline int selected_skill = -1;

void print_gui(WINDOW* win1, WINDOW* win2, WINDOW* party_win, WINDOW* quests_win);
void render_minimap(WINDOW *win, Player p);
void draw_info(WINDOW* info, int steps);
void draw_player_team_status(std::vector<Character> party, WINDOW* party_win);
void draw_player_team_status(std::vector<Character> party, WINDOW* party_win, int selected);
void set_text(WINDOW* textbox, std::string message);
void draw_inventory(WINDOW* inventory_win);
void use_item_on_char(bool all);
void show_item_description(WINDOW* textbox);
void draw_character_status(WINDOW* status);
void draw_character_equippable(WINDOW* equip_list, WINDOW* desc);
void draw_skill_menu(WINDOW* skill_list, WINDOW* desc);
void draw_skill_menu(WINDOW* skill_list, WINDOW* desc, int index);
void draw_skill_menu(WINDOW* skill_list, WINDOW* desc, int index, int selected);
void show_battle_gui(WINDOW* battle_window, WINDOW* textbox);
void draw_enemies(std::vector<Enemy> battle_enemies, WINDOW* battle_window);
void draw_battle_choices(WINDOW* battle_action, int battle_choice);
void draw_enemies(std::vector<Enemy> battle_enemies, WINDOW* battle_window, int selected_enemy);
