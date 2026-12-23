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
    for (const Event& event : maps[current_map].events) {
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

void run_event_script(int id, WINDOW* textbox, Player& p) {
	for (auto& script : scripts) {
		if (script.event_id != id) {
			continue;
		}
		switch (script.type) {
			case ActionType::SAY:
				set_text(textbox, script.text);
				break;
			case ActionType::GIVE_ITEM:
				obtain_item(textbox, script.value);
				break;
			case ActionType::REMOVE_ITEM:
				remove_item(textbox, script.value);
				break;
			case ActionType::WARP_TO: {
				for (const Event& event : maps[current_map].events) {
					if (event.id == id) {
						p.x = event.w_x;
						p.y = event.w_y;
						p.dir = -p.dir;
						p.dir = (p.dir + 2) % 4;
						break;
					}
				}
				break;
			}
			case ActionType::SET_FLAG:
				break;
			case ActionType::START_BATTLE:
				erase();
            	refresh();
            	start_battle();
            	erase();
            	refresh();
				break;
			case ActionType::IF_FLAG:
				break;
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


