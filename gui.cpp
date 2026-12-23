#include "include/gui.h"
#include "include/character.h"
#include <ncurses.h>
#include "include/items.h"
#include "include/player_vars.h"

void print_gui(WINDOW* win1, WINDOW* win2, WINDOW* party_win, WINDOW* quests_win) {
    box(win1, 0, 0);
    box(win2, 0, 0);
    // box(win3, 0, 0);
    box(party_win, 0, 0);
    box(quests_win, 0, 0);

    mvwprintw(win1, 0, (TEXTBOX_WIDTH - titolo.length())/2, titolo.c_str());
    mvwprintw(win2, 0, (ITEM_WIDTH - titolo2.length())/2, titolo2.c_str());
    mvwprintw(party_win, 0, (PARTY_WIDTH - titolo3.length())/2, titolo3.c_str());
    mvwprintw(quests_win, 0, (QUESTS_WIDTH - titolo4.length())/2, titolo4.c_str());
    // mvwprintw(win3, 0, (ITEM_WIDTH - titolo2.length())/2, "Equip");
    draw_inventory(win2);
    wrefresh(win1);
    wrefresh(win2);
    // wrefresh(win3);
    wrefresh(party_win);
    wrefresh(quests_win);
}

void render_minimap(WINDOW *win, Player p) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, maps[current_map].name.c_str());

    char dir_chars[4] = {'^', '>', 'v', '<'};

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x == p.x && y == p.y) {
                wattron(win, A_BOLD | A_REVERSE);
                mvwaddch(win, y + 2, x * 2 + 2, dir_chars[p.dir]);
                wattroff(win, A_BOLD | A_REVERSE);
            } else {
                char c = maps[current_map].minimap[y][x];
                switch (c) {
                    case 0:
                        c = '.';
                        break;
                    case 1:
                        c = '#';
                        break;
                    case 2:
                        c = '.';
                        break;
                }
                mvwaddch(win, y + 2, x * 2 + 2, c);
            }
        }
    }
    mvwprintw(win, MAP_H + 3, 2, "WASD/Arrows: Move");
    mvwprintw(win, MAP_H + 4, 2, "Q: Exit");
    wrefresh(win);
}

void draw_info(WINDOW* info, int steps) {
	wclear(info);
	box(info, 0, 0);
	mvwprintw(info, 0, (PARTY_WIDTH - 4)/2, "INFO");
	mvwprintw(info, 2, 2, "Money: %d", money);
	mvwprintw(info, 4, 2, "Next Enc.: %d", steps);
	mvwprintw(info, 6, 2, "Total Steps: %d", tot_steps);
	mvwprintw(info, 8, 2, "Defeated: %d", enemies_defeated);
	mvwprintw(info, 10, 2, "Game Overs: %d", game_overs);
	wrefresh(info);
}

void draw_player_team_status(std::vector<Character> party, WINDOW* party_win) {
    for (int i = 0; i < party.size(); i++) {
        wattron(party_win, COLOR_PAIR(4) | A_BOLD);

        if (selected_member == i) {
            wattron(party_win, A_REVERSE);
        }

        mvwprintw(party_win, 1 + i * 2, 1, party[i].get_name().c_str());



        wattroff(party_win, COLOR_PAIR(4) | A_BOLD);
        mvwprintw(party_win, 1 + i * 2, 12, "Lv. %d", party[i].get_level());

        if (selected_member == i) {
            wattroff(party_win, A_REVERSE);
        }
        mvwprintw(party_win, 2 + 2 * i, 2, "HP:%d/%d MP:%d", party[i].get_hp(), party[i].get_max_hp(), party[i].get_mp());
    }
}

void draw_player_team_status(std::vector<Character> party, WINDOW* party_win, int selected) {
	wclear(party_win);
	box(party_win, 0, 0);
    for (int i = 0; i < party.size(); i++) {
        wattron(party_win, COLOR_PAIR(4) | A_BOLD);

        if (selected == i) {
            wattron(party_win, A_REVERSE);
        }

        mvwprintw(party_win, 1 + i * 2, 1, party[i].get_name().c_str());



        wattroff(party_win, COLOR_PAIR(4) | A_BOLD);
        mvwprintw(party_win, 1 + i * 2, 12, "Lv. %d", party[i].get_level());

        if (selected == i) {
            wattroff(party_win, A_REVERSE);
        }
        mvwprintw(party_win, 2 + 2 * i, 2, "HP:%d/%d MP:%d", party[i].get_hp(), party[i].get_max_hp(), party[i].get_mp());
    }
    wrefresh(party_win);
}

void set_text(WINDOW* textbox, std::string message) {
	wclear(textbox);
	box(textbox, 0, 0);
    mvwprintw(textbox, 1, 2, "%s", message.c_str());
    mvwprintw(textbox, TEXTBOX_HEIGHT - 2, TEXTBOX_WIDTH - 12, "[ENTER...]");
    wrefresh(textbox);

    int k;
        while (1) {
            k = getch();
            if (k == '\n' || k == '\r' || k == KEY_ENTER || k == ' ') {
                break;
            }
        }
    wrefresh(textbox);
}

void draw_inventory(WINDOW* inventory_win) {
    int start = (page_offset-1) * item_per_page;
    int end = std::min((int)inventory.size(), page_offset * item_per_page);
    werase(inventory_win);
    box(inventory_win, 0, 0);
    max_item_page = ceil((float)inventory.size() / item_per_page);
    mvwprintw(inventory_win, ITEM_HEIGHT-1, 1, "%d/%d", page_offset, max_item_page);
    for (int i = start; i < end; i++) {
        int row = i - start;
        Item item = get_item_by_id(inventory[i].item_id);

        if (i == selected) {
            wattron(inventory_win, A_REVERSE);
        }

        mvwprintw(inventory_win, 1 + (row * 2), 2, "%-17s", item.name.c_str());

        if (i == selected) {
            wattroff(inventory_win, A_REVERSE);

        }
        mvwprintw(inventory_win, 2 + (row * 2), 16, "x%d", inventory[i].quantity);
    }
    wrefresh(inventory_win);
}

void use_item_on_char(bool all) {
    Item item = get_item_by_id(inventory[selected].item_id);

    int start;
    int end;

    if (all) {
        start = 0;
        end = (int)party.size();
    } else {
        start = selected_member;
        end = selected_member + 1;
    }

    for (int i = start; i < end; i++) {
        switch (item.type) {
            case ItemType::HEALING_HP:
                if (party[i].is_alive()) {
                    party[i].heal(item.amount);
                }
                break;

            case ItemType::HEALING_MP:
                party[i].restore_mp(item.amount);
                break;

            case ItemType::HEALING_BOTH:
                if (party[i].is_alive()) {
                    party[i].heal(item.amount);
                }
                party[i].restore_mp(item.amount);
                break;

            case ItemType::REVIVE:
                if (!party[i].is_alive()) {
                    party[i].heal(item.amount);
                }
                break;

            case ItemType::CURE_STATUS:
                if (item.status == StatusEffect::NONE) {
                    party[i].set_status("Normal");
                } else if (item.status == StatusEffect::POISON && party[i].get_status() == "Poison") {
                    party[i].set_status("Normal");
                } else if (item.status == StatusEffect::PARALYSIS && party[i].get_status() == "Paralysis") {
                    party[i].set_status("Normal");
                } else if (item.status == StatusEffect::SLEEP && party[i].get_status() == "Sleep") {
                    party[i].set_status("Normal");
                } else if (item.status == StatusEffect::CHARM && party[i].get_status() == "Charm") {
                    party[i].set_status("Normal");
                } else if (item.status == StatusEffect::MUTE && party[i].get_status() == "Mute") {
                    party[i].set_status("Normal");
                }
                break;

            default:
                break;
        }
    }
}

void show_item_description(WINDOW* textbox) {
    wclear(textbox);
    box(textbox, 0, 0);
    Item item = get_item_by_id(inventory[selected].item_id);
    mvwprintw(textbox, 1, 2, item.desc.c_str());
    wrefresh(textbox);
}

void draw_character_status(WINDOW *status) {
    wclear(status);
    box(status, 0, 0);
    mvwprintw(status, 0, (STATUS_WIDTH-6)/2, "STATUS");
    mvwprintw(status, 1, 2, "Name: %s", party[selected_member].get_name().c_str());
    mvwprintw(status, 2, 2, "Level: %d", party[selected_member].get_level());
    mvwprintw(status, 3, 2, "Exp:  %d", party[selected_member].get_exp());
    mvwprintw(status, 4, 2, "Next: %d", party[selected_member].get_exp());
    mvwprintw(status, 5, 2, "HP: %d/%d", party[selected_member].get_hp(), party[selected_member].get_max_hp());
    mvwprintw(status, 6, 2, "MP: %d/%d", party[selected_member].get_mp(), party[selected_member].get_max_mp());
    mvwprintw(status, 7, 2, "Attack: %d", party[selected_member].get_current_attack());
    mvwprintw(status, 8, 2, "Defense: %d", party[selected_member].get_current_defense());
    mvwprintw(status, 9, 2, "Intelligence: %d", party[selected_member].get_current_magic_attack());
    mvwprintw(status, 10, 2, "Magic Res: %d", party[selected_member].get_current_magic_resistance());
    mvwprintw(status, 11, 2, "Speed: %d", party[selected_member].get_current_speed());
    mvwprintw(status, 12, 2, "Luck: %d", party[selected_member].get_current_luck());
    mvwprintw(status, 13, 2, "##### EQUIP #####");
    if (selected_equip_slot == 0) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 14, 2, party[selected_member].get_weapon().c_str());
    if (selected_equip_slot == 1) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 15, 2, party[selected_member].get_gun().c_str());
    if (selected_equip_slot == 2) {
    	wattron(status, A_REVERSE);
    }
   	else {
   		wattroff(status, A_REVERSE);
   	}
    mvwprintw(status, 16, 2, party[selected_member].get_bullet().c_str());
    if (selected_equip_slot == 3) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 17, 2, party[selected_member].get_head().c_str());
    if (selected_equip_slot == 4) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 18, 2, party[selected_member].get_body().c_str());
    if (selected_equip_slot == 5) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 19, 2, party[selected_member].get_gloves().c_str());
    if (selected_equip_slot == 6) {
    	wattron(status, A_REVERSE);
    }
    else {
    	wattroff(status, A_REVERSE);
    }
    mvwprintw(status, 20, 2, party[selected_member].get_legs().c_str());
	wattroff(status, A_REVERSE);
    wrefresh(status);
    return;
}

void draw_character_equippable(WINDOW* equip_list, WINDOW* desc) {
    werase(equip_list);
    werase(desc);
    box(equip_list, 0, 0);
    box(desc, 0, 0);
    mvwprintw(equip_list, 0, (STATUS_WIDTH - 3) / 2, "EQUIP");

    int equip_count = 0;
    int equip_type = selected_equip_slot + 1;

    for (const auto& slot : inventory) {
        Item item = get_item_by_id(slot.item_id);
        if ((int)item.equip_type == equip_type) {
            if (selected_equip == equip_count) {
                wattron(equip_list, A_REVERSE);
                mvwprintw(desc, 2, 1, "%s", item.desc.c_str());
            }
            mvwprintw(equip_list, 2 * (equip_count + 1), 2, "%s x%d", item.name.c_str(), slot.quantity);
            if (selected_equip == equip_count) {
                wattroff(equip_list, A_REVERSE);
            }
            equip_count++;
        }
    }

    max_equip = equip_count;

    if (equip_count == 0) {
        mvwprintw(equip_list, 2, 2, "(None)");
    }

    wrefresh(equip_list);
    wrefresh(desc);
}

void draw_skill_menu(WINDOW* skill_list, WINDOW* desc) {
	wclear(skill_list);
	wclear(desc);
	box(skill_list, 0, 0);
	box(desc, 0, 0);
	int count = 0;
	std::string type_cost;
	mvwprintw(skill_list, 0, (STATUS_WIDTH-3)/2, "SKILLS");
	std::vector<Ability> abilities = party[selected_member].get_abilities();
	for (const auto& ability : abilities) {
		if (count == selected_skill) {
			mvwprintw(desc, 2, 1, "%s", ability.desc.c_str());
			wattron(skill_list, A_REVERSE);
		}
		mvwprintw(skill_list, (2 * count) + 2, 2, "%s", ability.name.c_str());
		if (ability.cost_type == AbilityCost::MP) {
			type_cost = "MP";
		}
		else {
			type_cost = "HP";
		}
		mvwprintw(skill_list, (2 * count) + 3, 13, "%d%s", ability.cost, type_cost.c_str());
		if (count == selected_skill) {
			wattroff(skill_list, A_REVERSE);
		}
		count++;
	}
	wrefresh(skill_list);
	wrefresh(desc);
}

void draw_skill_menu(WINDOW* skill_list, WINDOW* desc, int index) {
	wclear(skill_list);
	wclear(desc);
	box(skill_list, 0, 0);
	box(desc, 0, 0);
	int count = 0;
	std::string type_cost;
	mvwprintw(skill_list, 0, (STATUS_WIDTH-3)/2, "SKILLS");
	std::vector<Ability> abilities = party[index].get_abilities();
	for (const auto& ability : abilities) {
		if (count == selected_skill) {
			mvwprintw(desc, 2, 1, "%s", ability.desc.c_str());
			wattron(skill_list, A_REVERSE);
		}
		mvwprintw(skill_list, (2 * count) + 2, 2, "%s", ability.name.c_str());
		if (ability.cost_type == AbilityCost::MP) {
			type_cost = "MP";
		}
		else {
			type_cost = "HP";
		}
		mvwprintw(skill_list, (2 * count) + 3, 13, "%d%s", ability.cost, type_cost.c_str());
		if (count == selected_skill) {
			wattroff(skill_list, A_REVERSE);
		}
		count++;
	}
	wrefresh(skill_list);
	wrefresh(desc);
}

void draw_skill_menu(WINDOW* skill_list, WINDOW* desc, int index, int selected) {
	wclear(skill_list);
	wclear(desc);
	box(skill_list, 0, 0);
	box(desc, 0, 0);
	int count = 0;
	std::string type_cost;
	mvwprintw(skill_list, 0, (STATUS_WIDTH-3)/2, "SKILLS");
	std::vector<Ability> abilities = party[index].get_abilities();
	for (const auto& ability : abilities) {
		if (count == selected) {
			mvwprintw(desc, 2, 1, "%s", ability.desc.c_str());
			wattron(skill_list, A_REVERSE);
		}
		mvwprintw(skill_list, (2 * count) + 2, 2, "%s", ability.name.c_str());
		if (ability.cost_type == AbilityCost::MP) {
			type_cost = "MP";
		}
		else {
			type_cost = "HP";
		}
		mvwprintw(skill_list, (2 * count) + 3, 13, "%d%s", ability.cost, type_cost.c_str());
		if (count == selected) {
			wattroff(skill_list, A_REVERSE);
		}
		count++;
	}
	wrefresh(skill_list);
	wrefresh(desc);
}

void show_battle_gui(WINDOW* battle_window, WINDOW* textbox) {
	wrefresh(battle_window);
	wrefresh(textbox);
}

void draw_enemies(std::vector<Enemy> battle_enemies, WINDOW* battle_window) {
	wclear(battle_window);
	box(battle_window, 0, 0);
    int count = (int)battle_enemies.size();
    if (count == 0) return;

    for (int i = 0; i < count; i++) {
    	if (battle_enemies[i].is_alive()) {
    		const auto& sprite = battle_enemies[i].get_sprite();
	        int center_x = (GAME_WIDTH * (i + 1)) / (count + 1);
	        int start_x = center_x - (int)sprite[0].size() / 2;
	        int start_y = GAME_HEIGHT - 2 - (int)sprite.size();
	
	        for (int j = 0; j < (int)sprite.size(); j++) {
	            mvwprintw(battle_window, start_y + j, start_x, "%s", sprite[j].c_str());
	        }	
    	}
        
    }
    wrefresh(battle_window);
}

void draw_enemies(std::vector<Enemy> battle_enemies, WINDOW* battle_window, int selected_enemy) {
	wclear(battle_window);
	box(battle_window, 0, 0);
    int count = (int)battle_enemies.size();
    if (count == 0) return;

    for (int i = 0; i < count; i++) {
    	if (battle_enemies[i].is_alive()) {
    		if (i == selected_enemy) {
    			wattron(battle_window, A_REVERSE);
    		}
    		const auto& sprite = battle_enemies[i].get_sprite();
	        int center_x = (GAME_WIDTH * (i + 1)) / (count + 1);
	        int start_x = center_x - (int)sprite[0].size() / 2;
	        int start_y = GAME_HEIGHT - 2 - (int)sprite.size();
	
	        for (int j = 0; j < (int)sprite.size(); j++) {
	            mvwprintw(battle_window, start_y + j, start_x, "%s", sprite[j].c_str());
	        }
	        if (i == selected_enemy) {
	        	wattroff(battle_window, A_REVERSE);
	       	}	
    	}
        
    }
    wrefresh(battle_window);
}



void draw_battle_choices(WINDOW* battle_action, int battle_choice) {
	wclear(battle_action);
	box(battle_action, 0, 0);
	std::string option;
	for (int i=0; i < 6; i++) {
		if (battle_choice == i) {
			wattron(battle_action, A_REVERSE);
		}
		switch(i) {
			case 0:
				option = "ATTACK";
				break;
			case 1:
				option = "GUN";
				break;
			case 2:
				option = "SKILL";
				break;
			case 3:
				option = "ITEM";
				break;
			case 4:
				option = "DEFEND";
				break;
			case 5:
				option = "RUN";
				break;
		}
		mvwprintw(battle_action, 1+i, 2, option.c_str());
		if (battle_choice == i) {
			wattroff(battle_action, A_REVERSE);
		}
	}
	wrefresh(battle_action);
}
