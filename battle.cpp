#include "include/battle.h"

void start_battle() {
	std::vector<Enemy> battle_enemies;
	battle_enemies.push_back(get_enemy_by_id(1));
	battle_enemies.push_back(get_enemy_by_id(2));
	battle(battle_enemies);
}

void battle(std::vector<Enemy> battle_enemies) {
	WINDOW* battle_window = newwin(GAME_HEIGHT, GAME_WIDTH, 0, 25);
	WINDOW* textbox = newwin(TEXTBOX_HEIGHT, TEXTBOX_WIDTH, 24, 25);
	WINDOW* battle_action = newwin(BATTLE_ACTION_HEIGHT, BATTLE_ACTION_WIDTH, 21, 1);
	box(battle_window, 0, 0);
	box(textbox, 0, 0);
	box(battle_action, 0, 0);
	draw_enemies(battle_enemies, battle_window);
	if (battle_enemies.size() == 1) {
		mvwprintw(textbox, 2, 2, "%s appeared!", battle_enemies[0].get_name().c_str());	
	}
	else {
		mvwprintw(textbox, 2, 2, "%s and %s appeared!", battle_enemies[0].get_name().c_str(), battle_enemies[1].get_name().c_str());
	}
	show_battle_gui(battle_window, textbox);
	int ch;
	do {
	    ch = getch();
	} while (ch != '\n');
	wclear(textbox);
	box(textbox, 0, 0);
	
	int battle_choice = 0;
	while (1) {
		// start turn
		show_battle_gui(battle_window, textbox);
		draw_enemies(battle_enemies, battle_window);
		auto turn_order = get_turn_order(battle_enemies);
		for (const auto& actor : turn_order) {
			if (actor.is_player) {
				if (!party[actor.index].is_alive()) {
					continue;
				}
				do {
					mvwprintw(textbox, 2, 2, "What will %s do?", party[actor.index].get_name().c_str());
					draw_battle_choices(battle_action, battle_choice);
					wrefresh(textbox);
					ch = getch();
					// select action
					if (ch == KEY_UP && battle_choice > 0) {
						battle_choice--;
					}
					else if (ch == KEY_DOWN && battle_choice < 5) {
						battle_choice++;
					}
					else if (ch == '\n') {
						mvwprintw(textbox, 2, 2, "You attacked!");
						wrefresh(textbox);
						getch();
						break;
					}	
				} while (ch != '\n');
					// TODO: battle_actions
				
				
			}
			
			else {
				if (!battle_enemies[actor.index].is_alive()) {
					continue;
				}
			}
		}
		
	}
}

std::vector<TurnActor> get_turn_order(std::vector<Enemy> battle_enemies) {
	std::vector<TurnActor> order;
	for (int i=0; i<(int)party.size(); i++) {
		if (party[i].is_alive()) {
			order.push_back({true, i, party[i].get_current_speed()});
		}
	}

	for (int i=0; i < (int)battle_enemies.size(); i++) {
		if (battle_enemies[i].is_alive()) {
			order.push_back({false, i, battle_enemies[i].get_current_speed()});
		}
	}

	std::sort(order.begin(), order.end(), [](const TurnActor& a, const TurnActor& b) {
        return a.spd > b.spd;
    });

    return order;
}
