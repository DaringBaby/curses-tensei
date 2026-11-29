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
	box(battle_window, 0, 0);
	
	box(textbox, 0, 0);
	if (battle_enemies.size() == 1) {
		mvwprintw(textbox, 2, 2, "%s appeared!", battle_enemies[0].get_name().c_str());	
	}
	else {
		mvwprintw(textbox, 2, 2, "%s and %s appeared!", battle_enemies[0].get_name().c_str(), battle_enemies[1].get_name().c_str());
	}
	wrefresh(textbox);
	int ch;
	do {
	    ch = getch();
	} while (ch != '\n');
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "What will you do?");
	wrefresh(textbox);
	while (1) {
		show_battle_gui(battle_window, textbox);
		draw_enemies(battle_enemies, battle_window);

		
	}
}
