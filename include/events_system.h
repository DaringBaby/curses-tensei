#pragma once
#include "items.h"
#include "player_vars.h"
#include <string>
#include <vector>
enum EventType {
	CHEST, PERSON, WARP
};

enum WarpType {
	NONE, STAIRS_UP, STAIRS_DOWN, DOOR, TELEPORT
};

struct Chest {
	int id;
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

inline std::vector<Event> events = {
	{1, 8, 8, "Chest", EventType::CHEST, WarpType::NONE, true, 0, 0, 0, {2, false, 52}},
	{2, 1, 1, "Chest", EventType::CHEST, WarpType::NONE, true, 0, 0, 0, {3, false, 3}}
};

inline std::vector<Chest> chests = {
    {2, false, 52},
    {3, false, 3}
};



int check_event(int event_id);          // 0: person, 1: chest
bool check_opened_chest(int chest_id);
int check_event_present(int map_id, int p_x, int p_y);
std::string get_chest_item(int chest_id);


// TODO: finire
