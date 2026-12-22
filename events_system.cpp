#include "include/maps.h"
#include "include/player_vars.h"
#include "include/events_system.h"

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
            return get_item_by_id(event.chest->item_id).name;
        }
    }
    return "Nothing";
}

void run_event_script(int id, WINDOW* textbox, Player& p) {
	for (auto& script : scripts) {
		if (script.event_id != id) {
			continue;
		} 
		// todo: check flag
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
			case ActionType::WARP_TO:
				p.x = script.w_x;
				p.y = script.w_y;
				current_map = warp_to;
				p.dir = -p.dir;
				// warp
				break;
			case ActionType::SET_FLAG:
				// set flag
				break;
			case ActionType::START_BATTLE:
				// set battle id
				// doesnt reload ui after text
				erase();
            	refresh();
            	start_battle();
            	erase();
            	refresh();
				break;
		}
	}
	wclear(textbox);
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


