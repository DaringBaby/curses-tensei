#include "include/maps.h"
#include "include/player_vars.h"
#include "include/events_system.h"
#include "include/battle.h"
#include "include/gui.h"

int check_event(int event_id) {
    for (const Event& event : maps[current_map].events) {
        if (event.id == event_id) {
            return event.type;
        }
    }
    return -1;
}

bool check_opened_chest(int event_id) {
    for (const Event& event : maps[current_map].events) {
        if (event.id == event_id && event.chest.has_value()) {
            return event.chest->is_open;
        }
    }
    return false;
}

int check_event_present(int map_id, int p_x, int p_y) {
    // insert map_id
    for (const Event& event : maps[map_id].events) {
        if (event.active && event.pos_x == p_x && event.pos_y == p_y) {
            return event.id;
        }
    }
    return 0;
}

std::string get_chest_item(int event_id) {
    for (Event& event : maps[current_map].events) {
        if (event.id == event_id && event.type == EventType::CHEST && event.chest.has_value() && !event.chest->is_open) {
            event.chest->is_open = true;
            add_item(event.chest->item_id, 1);
            return get_item_by_id(event.chest->item_id).name;
        }
    }
    return "Nothing";
}

Event* get_event_by_id(int event_id) {
    for (Event& event : maps[current_map].events) {
        if (event.id == event_id) {
            return &event;
        }
    }
    return nullptr;
}

static bool flag_is_true(int id) {
	std::map<int, bool>::const_iterator it = flags.find(id);
	if (it == flags.end()) {
		return false;
	}
	return it->second;
}

void run_event_script(int id, WINDOW* textbox, Player& p) {
	bool skip = false;

	for (auto& script : scripts) {
		if (script.event_id != id) {
			continue;
		}

		if (script.type == ActionType::IF_FLAG) {
			if (!flag_is_true(script.value)) {
				skip = true;
			}
			else {
				skip = false;
			}
		}
		else if (script.type == ActionType::IF_NOT_FLAG) {
			if (flag_is_true(script.value)) {
				skip = true;
			}
			else {
				skip = false;
			}
		}
		else if (script.type == ActionType::ELSE) {
			skip = !skip;
		}
		else if (script.type == ActionType::ENDIF) {
			skip = false;
		}
		else if (skip) {
			continue;
		}
		else if (script.type == ActionType::SAY) {
			set_text(textbox, script.text);
		}
		else if (script.type == ActionType::GIVE_ITEM) {
			obtain_item(textbox, script.value);
		}
		else if (script.type == ActionType::REMOVE_ITEM) {
			remove_item(textbox, script.value);
		}
		else if (script.type == ActionType::WARP_TO) {
			for (const Event& event : maps[current_map].events) {
				if (event.id == id) {
					current_map = event.warp_to;
					p.x = event.w_x;
					p.y = event.w_y;
					p.dir = (p.dir + 2) % 4;
					break;
				}
			}
		}
		else if (script.type == ActionType::SET_FLAG) {
			flags[script.value] = true;
		}
		else if (script.type == ActionType::START_BATTLE) {
			erase();
            	refresh();
            	start_battle();
            	erase();
            	refresh();
		}
	}
	wclear(textbox);
	box(textbox, 0, 0);
	wrefresh(textbox);
}

void obtain_item(WINDOW* textbox, int value) {
	std::string item_name = get_item_by_id(value).name;
	std::string msg = std::format("You obtained: {}!", item_name);
	set_text(textbox, msg);
	add_item(value, 1);
}

void remove_item(WINDOW* textbox, int value) {
	std::string item_name = get_item_by_id(value).name;
	std::string msg = std::format ("You lost: {}!", item_name);
	set_text(textbox, msg);
	use_item(value);
}


