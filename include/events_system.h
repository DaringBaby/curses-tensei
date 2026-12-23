#pragma once
#include "items.h"
#include "player_vars.h"
#include "flags.h"
#include <ncurses.h>
#include <optional>
#include <string>
#include <vector>
#include <format>

struct Player;

enum EventType {
	CHEST, PERSON, WARP
};

enum WarpType {
	NONE, STAIRS_UP, STAIRS_DOWN, DOOR, TELEPORT
};

enum ActionType {
	SAY, GIVE_ITEM, REMOVE_ITEM, START_BATTLE, SET_FLAG, IF_FLAG, IF_NOT_FLAG, ELSE, ENDIF, WARP_TO
};

struct Chest {
	bool is_open;
	int item_id;
};

struct Event {
	int id, pos_x, pos_y;
	std::string name;
	EventType type;
	WarpType warp_type;
	bool active;
	int warp_to, w_x, w_y;
	std::optional<Chest> chest;
};


struct ScriptStep {
	int event_id;
	ActionType type;
	std::string text;
	int value;
};

// first script example

inline std::vector<ScriptStep> scripts = {
	{3, SAY, "Hi! This is the first script.", 0},
	{3, SAY, "Take this.", 0},
	{3, GIVE_ITEM, "", 4},
	// {3, START_BATTLE, "", 0},
	{3, SAY, "Goodbye!", 0},
	{4, WARP_TO, "", 0},
	{7, WARP_TO, "", 0},
	{8, IF_NOT_FLAG, "", 10},
	{8, SAY, "Oh, a visitor. Take this medicine.", 0},
	{8, GIVE_ITEM, "", 3},
	{8, SET_FLAG, "", 10},
	{8, ELSE, "", 0},
	{8, SAY, "You already got my medicine.", 0},
	{8, ENDIF, "", 0}
};



int check_event(int event_id);
bool check_opened_chest(int event_id);
int check_event_present(int map_id, int p_x, int p_y);
std::string get_chest_item(int event_id);
Event* get_event_by_id(int event_id);
void run_event_script(int id, WINDOW* textbox, Player& p);

void obtain_item(WINDOW* textbox, int value);
void remove_item(WINDOW* textbox, int value);

extern void wait_input();
