#include "include/battle.h"

void start_battle() {
	std::vector<Enemy> battle_enemies;
	battle_enemies.push_back(get_enemy_by_id(1));
	battle_enemies.push_back(get_enemy_by_id(2));
	battle(battle_enemies);
}

void battle(std::vector<Enemy>& battle_enemies) {
	WINDOW* battle_window = newwin(GAME_HEIGHT, GAME_WIDTH, 0, 25);
	WINDOW* textbox = newwin(TEXTBOX_HEIGHT, TEXTBOX_WIDTH, 24, 25);
	WINDOW* battle_action = newwin(BATTLE_ACTION_HEIGHT, BATTLE_ACTION_WIDTH, 21, 1);
	WINDOW* party_status = newwin(PARTY_HEIGHT, PARTY_WIDTH, 19, 75);
	WINDOW* inventory_win = newwin(ITEM_HEIGHT, ITEM_WIDTH, 0, 75);
	WINDOW* skills_win = newwin(STATUS_WIDTH, STATUS_HEIGHT, 0, 1);
	box(battle_window, 0, 0);
	box(textbox, 0, 0);
	box(battle_action, 0, 0);
	box(party_status, 0, 0);
	draw_player_team_status(party, party_status);
	draw_enemies(battle_enemies, battle_window);
	if (battle_enemies.size() == 1) {
		mvwprintw(textbox, 2, 2, "%s appeared!", battle_enemies[0].get_name().c_str());	
	}
	else {
		mvwprintw(textbox, 2, 2, "%s and %s appeared!", battle_enemies[0].get_name().c_str(), battle_enemies[1].get_name().c_str());
	}
	show_battle_gui(battle_window, textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int ch;
	int battle_choice = 0;
	int selected_enemy = 0;
	int selected_skill = 0;
	while (1) {
		// start turn
		draw_inventory(inventory_win);
		show_battle_gui(battle_window, textbox);
		draw_enemies(battle_enemies, battle_window);
		draw_player_team_status(party, party_status);
		wrefresh(party_status);
		auto turn_order = get_turn_order(battle_enemies);
		for (const auto& actor : turn_order) {
			if (actor.is_player) {
				if (!party[actor.index].is_alive()) {
					continue;
				}
				party[actor.index].set_defending(false);
				draw_skill_menu(skills_win, textbox, actor.index);
				battle_choice = 0;
				if (party[actor.index].get_status() != "Normal") {
					if (gen() % 3 < 2) {
						mvwprintw(textbox, 2, 2, "%s recovered from %s!", party[actor.index].get_name().c_str(), party[actor.index].get_status().c_str());
						wrefresh(textbox);
						party[actor.index].set_status("Normal");
						wait_input();
					}
				}
				if (party[actor.index].get_status() == "Paralysis") {
					mvwprintw(textbox, 2, 2, "%s is paralyzed!", party[actor.index].get_name().c_str());
					wrefresh(textbox);
					wait_input();
					continue;
				}
				else if (party[actor.index].get_status() == "Sleep") {
					mvwprintw(textbox, 2, 2, "%s is sleeping!", party[actor.index].get_name().c_str());
					wrefresh(textbox);
					wait_input();
					continue;
				}
				bool turn_done = false;
				while (!turn_done) {
					do {
						wclear(textbox);
						box(textbox, 0, 0);
						// TODO: STATUS EFFECTS: POISON, PARALYSIS, SLEEP, CHARM, MUTE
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
							break;
						}	
					} while (ch != '\n');
					wclear(textbox);
					box(textbox, 0, 0);
					std::vector<int> index_alive_enemies;
					turn_done = true;
					switch (battle_choice) {
					case 0:					// ATTACK
						if (party[actor.index].get_status() == "Charm") {
							mvwprintw(textbox, 2, 2, "%s is Charmed!", party[actor.index].get_name().c_str());
							wrefresh(textbox);
							wait_input();
							int rng = gen() % party.size();
							if (party[rng].is_alive()) {
								normal_attack(party[actor.index], party[rng], textbox);
							}
							continue;
						}

						// select attacker 
						index_alive_enemies.clear();
					
						for (int i = 0; i < (int)battle_enemies.size(); i++) {
							if (battle_enemies[i].is_alive()) {
								index_alive_enemies.push_back(i);
							}
						}
						if (index_alive_enemies.size() == 1) {
							normal_attack(party[actor.index], battle_enemies[index_alive_enemies[0]], textbox);
						}
						else if (index_alive_enemies.size() > 1) {
							int sel = 0;
							int n = (int)index_alive_enemies.size();

							bool cancelled = false;
							while (true) {
								draw_enemies(battle_enemies, battle_window, index_alive_enemies[sel]);
								wrefresh(battle_window);
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "Target: %s (ESC to cancel)", battle_enemies[index_alive_enemies[sel]].get_name().c_str());
								wrefresh(textbox);

								ch = getch();
								if (ch == KEY_LEFT) {
									sel = (sel - 1 + n) % n;
								}
								else if (ch == KEY_RIGHT) {
									sel = (sel + 1) % n;
								}
								else if (ch == 27) {
									cancelled = true;
									break;
								}
								else if (ch == '\n') {
									normal_attack(party[actor.index], battle_enemies[index_alive_enemies[sel]], textbox);
									break;
								}
							}
							if (cancelled) {
								battle_choice = 0;
								turn_done = false;
								break;
							}
						}
						break;
					case 1:
						if (party[actor.index].get_status() == "Charm") {
							wclear(textbox);
							box(textbox, 0, 0);
							mvwprintw(textbox, 2, 2, "%s is Charmed!", party[actor.index].get_name().c_str());
							wrefresh(textbox);
							wait_input();
							int rng = gen() % party.size();
							if (party[rng].is_alive()) {
								normal_attack(party[actor.index], party[rng], textbox);
							}
							continue;
						}

						// select attacker
						index_alive_enemies.clear();
						for (int i = 0; i < (int)battle_enemies.size(); i++) {
							if (battle_enemies[i].is_alive()) {
								index_alive_enemies.push_back(i);
							}
						}
						if (index_alive_enemies.size() == 1) {
							gun_attack(party[actor.index], battle_enemies[index_alive_enemies[0]], textbox);
						}
						else if (index_alive_enemies.size() > 1) {
							int sel = 0;
							int n = (int)index_alive_enemies.size();

							bool cancelled = false;
							while (true) {
								draw_enemies(battle_enemies, battle_window, index_alive_enemies[sel]);
								wrefresh(battle_window);
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "Target: %s (ESC to cancel)", battle_enemies[index_alive_enemies[sel]].get_name().c_str());
								wrefresh(textbox);

								ch = getch();
								if (ch == KEY_LEFT) {
									sel = (sel - 1 + n) % n;
								}
								else if (ch == KEY_RIGHT) {
									sel = (sel + 1) % n;
								}
								else if (ch == 27) {
									cancelled = true;
									break;
								}
								else if (ch == '\n') {
									gun_attack(party[actor.index], battle_enemies[index_alive_enemies[sel]], textbox);
									break;
								}
							}
							if (cancelled) {
								battle_choice = 0;
								turn_done = false;
								break;
							}
						}
						break;
					case 2:
					{
					if (party[actor.index].get_status() == "Charm") {
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s is Charmed!", party[actor.index].get_name().c_str());
						wrefresh(textbox);
						wait_input();
						int rng = gen() % party.size();
						if (party[rng].is_alive()) {
							normal_attack(party[actor.index], party[rng], textbox);
						}
						continue;
					}

					if (party[actor.index].get_status() == "Mute") {
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s is Muted!", party[actor.index].get_name().c_str());
						wrefresh(textbox);
						wait_input();
						continue;
					}

					bool cancelled = false;
					selected_skill = 0;
					while (1) {
						// TODO: when you have no skill?
						draw_skill_menu(skills_win, textbox, actor.index, selected_skill);
						ch = getch();
						if (ch == KEY_UP && selected_skill > 0) {
							selected_skill--;
						}
						else if (ch == KEY_DOWN && selected_skill < party[actor.index].get_abilities().size()-1) {
							selected_skill++;
						}
						else if (ch == 27) {
							cancelled = true;
							break;
						}
						if (ch == '\n') {
							break;
						}
						
					}
					if (cancelled) {
						battle_choice = 0;
						turn_done = false;
						break;
					}
					int index_to_use = 0;		// -1: ENTIRE PARTY, 0-3: actor.idx
					Ability skill = party[actor.index].get_abilities()[selected_skill];
					if (skill.target_type == AbilityTargetType::PLAYER) {
						if (skill.target_number == AbilityTargetNumber::ALL) {
							index_to_use = -1;
							if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::HP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_hp()) {
								party[actor.index].take_nonlethal_damage(party[actor.index].get_abilities()[selected_skill].cost);					
							}
							else if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::MP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_mp()) {
								party[actor.index].use_mp(party[actor.index].get_abilities()[selected_skill].cost);
							}
							else {
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "Not enough resources.");
								wait_input();
								wrefresh(textbox);
								continue;
							}
						}
						else {
							while (1) {
								// select where to cast (team)
								draw_player_team_status(party, party_status, index_to_use);
								ch = getch();
								if (ch == KEY_UP && index_to_use > 0) {
									index_to_use--;
								}
								else if (ch == KEY_DOWN && index_to_use < party.size() - 1) {
									index_to_use++;
								}
								else if (ch == 27) {
									cancelled = true;
									break;
								}
								if (ch == '\n') {
									if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::HP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_hp()) {
										party[actor.index].take_nonlethal_damage(party[actor.index].get_abilities()[selected_skill].cost);
										break;					
									}
									else if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::MP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_mp()) {
										party[actor.index].use_mp(party[actor.index].get_abilities()[selected_skill].cost);
										break;
									}
									else {
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "Not enough resources.");
										wait_input();
										wrefresh(textbox);
										continue;
									}
								}
							}
						if (cancelled) {
						battle_choice = 0;
						turn_done = false;
						break;
						}
						}
					}
					else if (skill.target_type == AbilityTargetType::ENEMY) {
						if (skill.target_number == AbilityTargetNumber::ALL) {
							index_to_use = -1;
							if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::HP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_hp()) {
								party[actor.index].take_nonlethal_damage(party[actor.index].get_abilities()[selected_skill].cost);	
								break;				
							}
							else if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::MP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_mp()) {
								party[actor.index].use_mp(party[actor.index].get_abilities()[selected_skill].cost);
								break;
							}
							else {
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "Not enough resources.");
								wait_input();
								wrefresh(textbox);
								continue;
							}
							
						}
						else {
							index_alive_enemies.clear();
							for (int i = 0; i < (int)battle_enemies.size(); i++) {
								if (battle_enemies[i].is_alive()) {
									index_alive_enemies.push_back(i);
								}
							}
							if (index_alive_enemies.size() == 1) {
								index_to_use = index_alive_enemies[0];
							}
							else if (index_alive_enemies.size() > 1) {
								int sel = 0;
								int n = (int)index_alive_enemies.size();
	
								while (1) {
									draw_enemies(battle_enemies, battle_window, index_alive_enemies[sel]);
									wrefresh(battle_window);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "Target: %s (ESC to cancel)", battle_enemies[index_alive_enemies[sel]].get_name().c_str());
									wrefresh(textbox);
	
									ch = getch();
									if (ch == KEY_LEFT) {
										sel = (sel - 1 + n) % n;
									}
									else if (ch == KEY_RIGHT) {
										sel = (sel + 1) % n;
									}
								else if (ch == 27) {
								cancelled = true;
								break;
								}
									else if (ch == '\n') {
										index_to_use = index_alive_enemies[sel];
										if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::HP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_hp()) {
											party[actor.index].take_nonlethal_damage(party[actor.index].get_abilities()[selected_skill].cost);					
											break;
										}
										else if (party[actor.index].get_abilities()[selected_skill].cost_type == AbilityCost::MP && party[actor.index].get_abilities()[selected_skill].cost <= party[actor.index].get_mp()) {
											party[actor.index].use_mp(party[actor.index].get_abilities()[selected_skill].cost);
											break;
										}
										else {
											wclear(textbox);
											box(textbox, 0, 0);
											mvwprintw(textbox, 2, 2, "Not enough resources.");
											wait_input();
											wrefresh(textbox);
											continue;
										}	
									}
								}
							}
						}
					}

					if (cancelled) {
						battle_choice = 0;
						turn_done = false;
						break;
					}

					draw_player_team_status(party, party_status, index_to_use);
					// test spell
					wclear(textbox);
					box(textbox, 0, 0);
					mvwprintw(textbox, 2, 2, "%s used %s!", party[actor.index].get_name().c_str(), party[actor.index].get_abilities()[selected_skill].name.c_str());
					wrefresh(textbox);
					wait_input();
					
					// check ability type
					switch (skill.type) {
						case AbilityType::HEALING:
							healing_skill(textbox, skill, index_to_use, actor.index);
							break;
						case AbilityType::REVIVE:
							revive_skill(textbox, skill, index_to_use, actor.index);
							break;
						case AbilityType::CURE_STATUS:
							cure_status_skill(textbox, skill, index_to_use);
							break;
						case AbilityType::PUT_STATUS:
							put_status_skill(textbox, skill, index_to_use, battle_enemies);
							break;
						case AbilityType::DAMAGING:
							damaging_skill_to_enemy(textbox, skill, index_to_use, actor.index, battle_enemies);
							break;
						case AbilityType::BUFF:
							if (skill.target_type == AbilityTargetType::PLAYER) {
								buff_skill_player(textbox, skill, index_to_use);
							}
							else {
								buff_skill_enemy(textbox, skill, index_to_use, battle_enemies);
							}
							break;
						case AbilityType::UTILITIES:
							// can't use them
							break;
						}
					break;
					}
				case 3:
					{
					// select item
					selected = 0;
					page_offset = 1;
					if (inventory.empty()) {
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "Inventory is empty.");
						wrefresh(textbox);
						wait_input();
						battle_choice = 0;
						turn_done = false;
						break;
					}
					bool cancelled = false;
					while (1) {
						show_item_description(textbox);
						draw_inventory(inventory_win);
						ch = getch();
						if (ch == KEY_UP && selected > item_per_page * (page_offset-1)) {
			                selected--;
			            }
			            else if (ch == KEY_DOWN && selected < inventory.size()-1 && selected < (page_offset * item_per_page)-1) {
			                selected++;
			            }
			            else if (ch == 27) {
			                cancelled = true;
			                break;
			            }
			            else if (ch == 'z' && page_offset > 1) {
			                page_offset--;
			                selected = (item_per_page * page_offset) - 1;
			            }
			            else if (ch == 'x' && page_offset < max_item_page) {
			                page_offset++;
			                selected = (item_per_page * (page_offset-1));
			            }
			            else if (ch == '\n' && get_item_by_id(inventory[selected].item_id).activable_in_battle) {
			                break;
			            }
					}
					if (cancelled) {
						battle_choice = 0;
						turn_done = false;
						break;
					}
					Item item = get_item_by_id(inventory[selected].item_id);
					// check index to use (enemy selection)
					int index_to_use = 0;
					if (item.target_number == TargetNumber::ALL) {
						index_to_use = -1;
					}
					else {
						if (item.target_type == TargetType::PLAYER) {
							while (1) {
								draw_player_team_status(party, party_status, index_to_use);
								ch = getch();
								if (ch == KEY_UP && index_to_use > 0) {
									index_to_use--;
								}
								else if (ch == KEY_DOWN && index_to_use < party.size() - 1) {
									index_to_use++;
								}
								else if (ch == 27) {
									cancelled = true;
									break;
								}
								if (ch == '\n') {
									break;
								}	
							}
							
						}
						if (cancelled) {
						battle_choice = 0;
						turn_done = false;
						break;
						}
						else {
							index_alive_enemies.clear();
							for (int i = 0; i < (int)battle_enemies.size(); i++) {
								if (battle_enemies[i].is_alive()) {
									index_alive_enemies.push_back(i);
								}
							}
							if (index_alive_enemies.size() == 1) {
								index_to_use = index_alive_enemies[0];
							}
							else if (index_alive_enemies.size() > 1) {
								int sel = 0;
								int n = (int)index_alive_enemies.size();
	
								while (1) {
									draw_enemies(battle_enemies, battle_window, index_alive_enemies[sel]);
									wrefresh(battle_window);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "Target: %s (ESC to cancel)", battle_enemies[index_alive_enemies[sel]].get_name().c_str());
									wrefresh(textbox);
	
									ch = getch();
									if (ch == KEY_LEFT) {
										sel = (sel - 1 + n) % n;
									}
									else if (ch == KEY_RIGHT) {
										sel = (sel + 1) % n;
									}
									else if (ch == 27) {
										cancelled = true;
										break;
									}
									else if (ch == '\n') {
										index_to_use = index_alive_enemies[sel];
										break;	
									}
								}
							}
						}
					}

								if (cancelled) {
									battle_choice = 0;
									turn_done = false;
									break;
								}
					// apply effects
					switch (item.type) {
						case ItemType::HEALING_HP:
							if (index_to_use == -1) {
								for (Character& member : party) {
									if (member.is_alive()) {
										member.heal(item.amount);
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s healed for %d HP!", member.get_name().c_str(), item.amount);
										wrefresh(textbox);
										wait_input();
									}
									else {
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s cannot be cured.", member.get_name().c_str());
										wrefresh(textbox);
										wait_input();
									}
								}
							}
							else {
								Character& member = party[index_to_use];
								if (member.is_alive()) {
									member.heal(item.amount);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s healed for %d HP!", member.get_name().c_str(), item.amount);
									wrefresh(textbox);
									wait_input();
								}
								else {
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s cannot be cured.", member.get_name().c_str());
									wrefresh(textbox);
									wait_input();
								}
							}
							break;
						case ItemType::HEALING_MP:
							if (index_to_use == -1) {
								for (Character& member : party) {
									member.restore_mp(item.amount);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s got %d MP back!", member.get_name().c_str(), item.amount);
									wrefresh(textbox);
									wait_input();
								}
							}
							else {
								Character& member = party[index_to_use];
								member.restore_mp(item.amount);
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "%s got %d MP back!", member.get_name().c_str(), item.amount);
								wrefresh(textbox);
								wait_input();
							}
							break;
						case ItemType::HEALING_BOTH:
							if (index_to_use == -1) {
								for (Character& member : party) {
									if (member.is_alive()) {
										member.heal(item.amount);
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s healed for %d HP!", member.get_name().c_str(), item.amount);
										wrefresh(textbox);
										wait_input();
									}
									member.restore_mp(item.amount);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s got %d MP back!", member.get_name().c_str(), item.amount);
									wrefresh(textbox);
									wait_input();
								}
							}
							else {
								Character& member = party[index_to_use];
								if (member.is_alive()) {
									member.heal(item.amount);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s healed for %d HP!", member.get_name().c_str(), item.amount);
									wrefresh(textbox);
									wait_input();
								}
								member.restore_mp(item.amount);
								wclear(textbox);
								box(textbox, 0, 0);
								mvwprintw(textbox, 2, 2, "%s got %d MP back!", member.get_name().c_str(), item.amount);
								wrefresh(textbox);
								wait_input();
							}
							break;
						case ItemType::REVIVE:
							if (index_to_use == -1) {
								for (Character& member : party) {
									if (!member.is_alive()) {
										member.heal(item.amount);
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s was revived!", member.get_name().c_str());
										wrefresh(textbox);
										wait_input();
									}
									else {
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s could not be revived.", member.get_name().c_str());
										wrefresh(textbox);
										wait_input();
									}
								}
							}
							else {
								Character& member = party[index_to_use];
								if (!member.is_alive()) {
									member.heal(item.amount);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s was revived!", member.get_name().c_str());
									wrefresh(textbox);
									wait_input();
								}
								else {
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s could not be revived.", member.get_name().c_str());
									wrefresh(textbox);
									wait_input();
								}
							}
							break;
						case ItemType::CURE_STATUS:
							if (index_to_use == -1) {
								for (Character& member : party) {
									bool cured = false;
									if (item.status == StatusEffect::NONE) {
					                    member.set_status("Normal");
					                    cured = true;
					                } else if (item.status == StatusEffect::POISON && member.get_status() == "Poison") {
					                    member.set_status("Normal");
					                    cured = true;
					                } else if (item.status == StatusEffect::PARALYSIS && member.get_status() == "Paralysis") {
					                    member.set_status("Normal");
					                    cured = true;
					                } else if (item.status == StatusEffect::SLEEP && member.get_status() == "Sleep") {
					                    member.set_status("Normal");
					                    cured = true;
					                } else if (item.status == StatusEffect::CHARM && member.get_status() == "Charm") {
					                    member.set_status("Normal");
					                    cured = true;
					                } else if (item.status == StatusEffect::MUTE && member.get_status() == "Mute") {
					                    member.set_status("Normal");
					                    cured = true;
					                }
					                wclear(textbox);
					                box(textbox, 0, 0);
					                if (cured) {
					                	mvwprintw(textbox, 2, 2, "%s was cured!", member.get_name().c_str());
					                }
					                else {
					                	mvwprintw(textbox, 2, 2, "%s could not be cured.", member.get_name().c_str());
					                }
					                wrefresh(textbox);
					                wait_input();
								}
								
							}
							else {
								Character& member = party[index_to_use];
								bool cured = false;
								if (item.status == StatusEffect::NONE) {
				                    member.set_status("Normal");
				                    cured = true;
				                } else if (item.status == StatusEffect::POISON && member.get_status() == "Poison") {
				                    member.set_status("Normal");
				                    cured = true;
				                } else if (item.status == StatusEffect::PARALYSIS && member.get_status() == "Paralysis") {
				                    member.set_status("Normal");
				                    cured = true;
				                } else if (item.status == StatusEffect::SLEEP && member.get_status() == "Sleep") {
				                    member.set_status("Normal");
				                    cured = true;
				                } else if (item.status == StatusEffect::CHARM && member.get_status() == "Charm") {
				                    member.set_status("Normal");
				                    cured = true;
				                } else if (item.status == StatusEffect::MUTE && member.get_status() == "Mute") {
				                    member.set_status("Normal");
				                    cured = true;
				                }
				                wclear(textbox);
				                box(textbox, 0, 0);
				                if (cured) {
				                	mvwprintw(textbox, 2, 2, "%s was cured!", member.get_name().c_str());
				                }
				                else {
				                	mvwprintw(textbox, 2, 2, "%s could not be cured.", member.get_name().c_str());
				                }
				                wrefresh(textbox);
				                wait_input();
							}
							break;
						case ItemType::PUT_STATUS:
						{
							std::string status;
							switch (item.status) {
								case StatusEffect::POISON:
									status = "Poison";
									break;
								case StatusEffect::PARALYSIS:
									status = "Paralysis";
									break;
								case StatusEffect::SLEEP:
									status = "Sleep";
									break;
								case StatusEffect::CHARM:
									status = "Charm";
									break;
								case StatusEffect::MUTE:
									status = "Mute";
									break;
							}
							if (index_to_use == -1) {
								for (Enemy& enemy : battle_enemies) {
									if (enemy.is_alive() && enemy.get_status() == "Normal" && gen() % 4 < 3) {
										enemy.set_status(status);
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s was afflicted by %s", enemy.get_name().c_str(), status.c_str());
										wrefresh(textbox);
										wait_input();
									}
									else {
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s couldn't be affected.", enemy.get_name().c_str());
										wrefresh(textbox);
										wait_input();
									}
								}
							}
							else {
								Enemy& enemy = battle_enemies[index_to_use];
								if (enemy.is_alive() && enemy.get_status() == "Normal" && gen() % 4 < 3) {
									enemy.set_status(status);
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s was afflicted by %s", enemy.get_name().c_str(), status.c_str());
									wrefresh(textbox);
									wait_input();
								}
								else {
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s couldn't be affected.", enemy.get_name().c_str());
									wrefresh(textbox);
									wait_input();
								}
							}
							break;
						}
						case ItemType::BUFF:
							if (index_to_use == -1) {
						        for (Character& member : party) {
						            if (!member.is_alive()) {
						                wclear(textbox);
						                box(textbox, 0, 0);
						                mvwprintw(textbox, 2, 2, "%s cannot be buffed.", member.get_name().c_str());
						                wrefresh(textbox);
						                wait_input();
						                continue;
						            }
						            if (item.attack_boost != 0) {
						                member.modify_attack(item.attack_boost);
						            }
						            if (item.defense_boost != 0) {
						                member.modify_defense(item.defense_boost);
						            }
						            if (item.magic_attack_boost != 0) {
						                member.modify_magic_attack(item.magic_attack_boost);
						            }
						            if (item.magic_resistance_boost != 0) {
						                member.modify_magic_resistance(item.magic_resistance_boost);
						            }
						            if (item.speed_boost != 0) {
						                member.modify_speed(item.speed_boost);
						            }
						            if (item.luck_boost != 0) {
						                member.modify_luck(item.luck_boost);
						            }
						            wclear(textbox);
						            box(textbox, 0, 0);
						            mvwprintw(textbox, 2, 2, "%s's stats rose!", member.get_name().c_str());
						            wrefresh(textbox);
						            wait_input();
						        }
						    }
						    else {
						        Character& member = party[index_to_use];
						        if (!member.is_alive()) {
						            wclear(textbox);
						            box(textbox, 0, 0);
						            mvwprintw(textbox, 2, 2, "%s cannot be buffed.", member.get_name().c_str());
						            wrefresh(textbox);
						            wait_input();
						        }
						        else {
						            if (item.attack_boost != 0) {
						                member.modify_attack(item.attack_boost);
						            }
						            if (item.defense_boost != 0) {
						                member.modify_defense(item.defense_boost);
						            }
						            if (item.magic_attack_boost != 0) {
						                member.modify_magic_attack(item.magic_attack_boost);
						            }
						            if (item.magic_resistance_boost != 0) {
						                member.modify_magic_resistance(item.magic_resistance_boost);
						            }
						            if (item.speed_boost != 0) {
						                member.modify_speed(item.speed_boost);
						            }
						            if (item.luck_boost != 0) {
						                member.modify_luck(item.luck_boost);
						            }
						            wclear(textbox);
						            box(textbox, 0, 0);
						            mvwprintw(textbox, 2, 2, "%s's stats rose!", member.get_name().c_str());
						            wrefresh(textbox);
						            wait_input();
						        }
						    }
						    break;
						case ItemType::DAMAGING:
							if (index_to_use == -1) {
								for (Enemy& enemy : battle_enemies) {
									if (enemy.is_alive()) {
										int damage = item.amount;
										if (enemy.get_affinity(item.element) == Affinity::WEAK) {
											damage = damage * 2;
										}
										else if (enemy.get_affinity(item.element) == Affinity::RESIST) {
											damage = damage / 2;
										}
										if (enemy.get_defending()) {
											damage = damage / 2;
										}
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s took %d damage!", enemy.get_name().c_str(), damage);
										wrefresh(textbox);
										wait_input();
										enemy.take_damage(damage);

										if (!enemy.is_alive()) {
											wclear(textbox);
											box(textbox, 0, 0);
											mvwprintw(textbox, 2, 2, "%s was defeated!", enemy.get_name().c_str());
											wrefresh(textbox);
											wait_input();
										}
									}
								}
							}
							else {
								Enemy& enemy = battle_enemies[index_to_use];
								if (enemy.is_alive()) {
									int damage = item.amount;
									if (enemy.get_affinity(item.element) == Affinity::WEAK) {
										damage = damage * 2;
									}
									else if (enemy.get_affinity(item.element) == Affinity::RESIST) {
										damage = damage / 2;
									}
									if (enemy.get_defending()) {
										damage = damage / 2;
									}
									wclear(textbox);
									box(textbox, 0, 0);
									mvwprintw(textbox, 2, 2, "%s took %d damage!", enemy.get_name().c_str(), damage);
									wrefresh(textbox);
									wait_input();
									enemy.take_damage(damage);

									if (!enemy.is_alive()) {
										wclear(textbox);
										box(textbox, 0, 0);
										mvwprintw(textbox, 2, 2, "%s was defeated!", enemy.get_name().c_str());
										wrefresh(textbox);
										wait_input();
									}
								}
							}
							break;
						}

						use_item(item.id);
						break;
						}
					case 4:
						// defending
						party[actor.index].set_defending(true);
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s prepares to defend!", party[actor.index].get_name().c_str());
						wrefresh(textbox);
						wait_input();
						break;
					case 5: {
					    int party_spd = 0;
					    int enemy_spd = 0;
					    for (const auto& member : party) {
					        if (member.is_alive()) {
					            party_spd += member.get_current_speed();
					        }
					    }
					    for (const auto& enemy : battle_enemies) {
					        if (enemy.is_alive()) {
					            enemy_spd += enemy.get_current_speed();
					        }
					    }
					
					    int chance = 50 + (party_spd - enemy_spd) * 3 + party[actor.index].get_current_luck();
					    chance = std::clamp(chance, 10, 90);
					
					    if ((int)(gen() % 100) < chance) {
					        for (auto& member : party) {
					            member.reset_combat_stats();
					        }
					        wclear(textbox);
					        box(textbox, 0, 0);
					        mvwprintw(textbox, 2, 2, "You ran away!");
					        wrefresh(textbox);
					        wait_input();
					        battle_choice = 0;
					        delwin(textbox);
	        				delwin(battle_action);
	        				delwin(party_status);
	        				delwin(inventory_win);
	        				delwin(skills_win);
					        return;
					    }
					
					    wclear(textbox);
					    box(textbox, 0, 0);
					    mvwprintw(textbox, 2, 2, "Couldn't escape!");
					    wrefresh(textbox);
					    wait_input();
					    break;
					}
				}
				}
				
				if (party[actor.index].get_status() == "Poison") {
					wait_input();
					int hp_lost = party[actor.index].get_max_hp()/10;
					party[actor.index].take_nonlethal_damage(hp_lost);
					mvwprintw(textbox, 2, 2, "%s lost %d HP due to Poison.", party[actor.index].get_name().c_str(), hp_lost);
					wrefresh(textbox);
					wait_input();
				}
				
			}
			
			else {
				if (!battle_enemies[actor.index].is_alive()) {
					continue;
				}
				battle_enemies[actor.index].set_defending(false);
				wclear(textbox);
				box(textbox, 0, 0);
				
				if (battle_enemies[actor.index].get_status() != "Normal") {
					if (gen() % 3 < 2) {
						mvwprintw(textbox, 2, 2, "%s recovered from %s!", battle_enemies[actor.index].get_name().c_str(), battle_enemies[actor.index].get_status().c_str());
						wrefresh(textbox);
						battle_enemies[actor.index].set_status("Normal");
						wait_input();
					}
				}
				if (battle_enemies[actor.index].get_status() == "Paralysis") {
					mvwprintw(textbox, 2, 2, "%s is paralyzed!", battle_enemies[actor.index].get_name().c_str());
					wrefresh(textbox);
					wait_input();
					continue;
				}
				else if (battle_enemies[actor.index].get_status() == "Sleep") {
					mvwprintw(textbox, 2, 2, "%s is sleeping!", battle_enemies[actor.index].get_name().c_str());
					wrefresh(textbox);
					wait_input();
					continue;
				}
				else if (battle_enemies[actor.index].get_status() == "Charm") {
					mvwprintw(textbox, 2, 2, "%s is Charmed!", battle_enemies[actor.index].get_name().c_str());
					wrefresh(textbox);
					wait_input();
					int rng = gen() % battle_enemies.size();
					if (battle_enemies[rng].is_alive()) {
						normal_attack(battle_enemies[actor.index], battle_enemies[rng], textbox);
					}
					continue;
				}
				int enemy_action_rng = gen() % 10;
				switch (enemy_action_rng) {
					case 0:				// DO NOTHING
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s did nothing!", battle_enemies[actor.index].get_name().c_str());
						wrefresh(textbox);
						wait_input();
						break;
					case 1:
					case 2:
					case 3:				// NORMAL ATTACK
					{
						bool hittable = false;
						int rng_idx;
						do {
							rng_idx = gen() % party.size();
							if (party[rng_idx].is_alive()) {
								hittable = true;
							}
						} while (!hittable);
						normal_attack(battle_enemies[actor.index], party[rng_idx], textbox);
						break;
					}
					case 4:
					case 5:
					case 6:
					case 7:				// USE SKILL
					{
						bool used_skill = enemy_use_skill(textbox, actor.index, battle_enemies);
						if (!used_skill) {
							bool hittable = false;
							int rng_idx;
							do {
								rng_idx = gen() % party.size();
								if (party[rng_idx].is_alive()) {
									hittable = true;
								}
							} while (!hittable);
							normal_attack(battle_enemies[actor.index], party[rng_idx], textbox);
						}
						break;
					}
					case 8:
					case 9:
						battle_enemies[actor.index].set_defending(true);
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s is defending!", battle_enemies[actor.index].get_name().c_str());
						wrefresh(textbox);
						wait_input();
						break;
					}
					
				if (battle_enemies[actor.index].get_status() == "Poison") {
					int hp_lost = battle_enemies[actor.index].get_max_hp()/10;
					battle_enemies[actor.index].take_nonlethal_damage(hp_lost);
					mvwprintw(textbox, 2, 2, "%s lost %d HP due to Poison.", battle_enemies[actor.index].get_name().c_str(), hp_lost);
					wrefresh(textbox);
					wait_input();
				}
						
			}
				
			
			draw_enemies(battle_enemies, battle_window);
			if (check_team_loss()) {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "You lose!");
				wrefresh(textbox);
				wait_input();
				battle_choice = 0;
				for (auto& member : party) {
					member.heal(1);
					member.reset_combat_stats();
				}
				game_overs++;
				delwin(textbox);
				delwin(battle_action);
				delwin(party_status);
				delwin(inventory_win);
				delwin(skills_win);
				return;
			};
			if (check_enemy_loss(battle_enemies)) {
				for (auto& member : party) {
					member.reset_combat_stats();
				}
				int enemy_gold = 0;
				int enemy_exp = 0;
				for (auto& enemy : battle_enemies) {
					enemies_defeated++;
					enemy_gold += enemy.get_money_reward();
					enemy_exp += enemy.get_exp_reward();
				}
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "You won! ");
				wrefresh(textbox);
				wait_input();
				
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "You gained %d gold.", enemy_gold);
				wrefresh(textbox);
				wait_input();

				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "You gained %d exp points.", enemy_exp);
				wrefresh(textbox);
				wait_input();

				money += enemy_gold;

				for (auto& member : party) {
					if (!member.is_alive()) {
						continue;
					}
					if (member.gain_exp(enemy_exp)) {
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s leveled up!", member.get_name().c_str());
						wrefresh(textbox);
						wait_input();
					}
				}

				for (auto& enemy : battle_enemies) {
					if (enemy.get_drop_chance() != 0 && gen() % 100 < enemy.get_drop_chance()) {
						add_item(enemy.get_drop_item_id(), 1);
						wclear(textbox);
						box(textbox, 0, 0);
						mvwprintw(textbox, 2, 2, "%s dropped %s!", enemy.get_name().c_str(), get_item_by_id(enemy.get_drop_item_id()).name.c_str());
						wrefresh(textbox);
						wait_input();
					}
				}
				
				battle_choice = 0;
				erase();
				return;
			};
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

void wait_input() {
	bool next = false;
	do {
		int ch = getch();
		if (ch == '\n') {
			next = true;
		}
	} while (next == false);
	return;
}

void set_battle_textbox(WINDOW* textbox, std::string text) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, text.c_str());
	wrefresh(textbox);
}

void normal_attack(const Character& attacker, Enemy& defender, WINDOW* textbox) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s attacked %s!", attacker.get_name().c_str(), defender.get_name().c_str());
	wrefresh(textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int damage = std::max(0, melee_attack_power(attacker) - defender.get_current_defense());
	if (defender.get_affinity(AbilityElement::PHYSICAL) == Affinity::RESIST) {
		damage = damage / 2;
	}
	else if (defender.get_affinity(AbilityElement::PHYSICAL) == Affinity::WEAK) {
		damage = damage * 2;
	}
	if (defender.get_defending()) {
		damage = damage / 2;
	}
	mvwprintw(textbox, 2, 2, "%s dealt %d damage!", attacker.get_name().c_str(), damage);
	defender.take_damage(damage);
	wrefresh(textbox);
	wait_input();
	return;
}

void normal_attack(const Character& attacker, Character& defender, WINDOW* textbox) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s attacked %s!", attacker.get_name().c_str(), defender.get_name().c_str());
	wrefresh(textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int damage = std::max(0, melee_attack_power(attacker) - defender.get_current_defense());
	if (defender.get_defending()) {
		damage = damage / 2;
	}
	mvwprintw(textbox, 2, 2, "%s dealt %d damage!", attacker.get_name().c_str(), damage);
	defender.take_damage(damage);
	wrefresh(textbox);
	wait_input();
	return;
}

void normal_attack(const Enemy& attacker, Enemy& defender, WINDOW* textbox) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s attacked %s!", attacker.get_name().c_str(), defender.get_name().c_str());
	wrefresh(textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int damage = std::max(0, attacker.get_current_attack() - defender.get_current_defense());
	if (defender.get_defending()) {
		damage = damage / 2;
	}
	mvwprintw(textbox, 2, 2, "%s dealt %d damage!", attacker.get_name().c_str(), damage);
	defender.take_damage(damage);
	wrefresh(textbox);
	wait_input();
	return;
}

void normal_attack(const Enemy& attacker, Character& defender, WINDOW* textbox) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s attacked %s!", attacker.get_name().c_str(), defender.get_name().c_str());
	wrefresh(textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int damage = std::max(0, attacker.get_current_attack() - defender.get_current_defense());
	if (defender.get_defending()) {
		damage = damage / 2;
	}
	mvwprintw(textbox, 2, 2, "%s dealt %d damage!", attacker.get_name().c_str(), damage);
	defender.take_damage(damage);
	wrefresh(textbox);
	wait_input();
	return;
}

void gun_attack(const Character& attacker, Enemy& defender, WINDOW* textbox) {
	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s shot %s!", attacker.get_name().c_str(), defender.get_name().c_str());
	wrefresh(textbox);
	wait_input();
	wclear(textbox);
	box(textbox, 0, 0);
	int damage = std::max(0, gun_attack_power(attacker) - defender.get_current_defense());
	if (defender.get_affinity(AbilityElement::GUN) == Affinity::RESIST) {
		damage = damage / 2;
	}
	else if (defender.get_affinity(AbilityElement::GUN) == Affinity::WEAK) {
		damage = damage * 2;
	}
	if (defender.get_defending()) {
		damage = damage / 2;
	}
	mvwprintw(textbox, 2, 2, "%s dealt %d damage!", attacker.get_name().c_str(), damage);
	defender.take_damage(damage);
	wrefresh(textbox);
	wait_input();
	std::string b_name = attacker.get_bullet();
	Item bullet = get_item_by_name(b_name);
	std::string status_to_apply;
	switch (bullet.status) {
		case StatusEffect::POISON:
			status_to_apply = "Poison";
			break;
		case StatusEffect::PARALYSIS:
			status_to_apply = "Paralysis";
			break;
		case StatusEffect::SLEEP:
			status_to_apply = "Sleep";
			break;
		case StatusEffect::CHARM:
			status_to_apply = "Charm";
			break;
		case StatusEffect::MUTE:
			status_to_apply = "Mute";
			break;
		default:
			status_to_apply = "";
			break;
	}
	if (status_to_apply != "" && gen() % 4 == 0 && defender.get_status() == "Normal") {
		defender.set_status(status_to_apply);
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s applied %s to %s!", attacker.get_name().c_str(), status_to_apply.c_str(), defender.get_name().c_str());
		wrefresh(textbox);
		wait_input();
	}
	
}

bool check_team_loss() {
	for (const auto& member : party) {
		if (member.is_alive()) {
			return false;
		}
	}
	return true;
}

bool check_enemy_loss(std::vector<Enemy> battle_enemies) {
	for (const auto& enemy : battle_enemies) {
		if (enemy.is_alive()) {
			return false;
		}
	}
	return true;
}

int melee_attack_power(const Character& attacker) {
    int atk = attacker.get_current_attack();

    if (attacker.get_gun() != "None") {
        std::string g_name = attacker.get_gun();
        atk -= get_item_by_name(g_name).attack_boost;
    }
    if (attacker.get_bullet() != "None") {
        std::string b_name = attacker.get_bullet();
        atk -= get_item_by_name(b_name).attack_boost;
    }

    return std::max(0, atk);
}

int gun_attack_power(const Character& attacker) {
	int atk = attacker.get_current_attack();

	if (attacker.get_weapon() != "None") {
		std::string w_name = attacker.get_weapon();
		atk -= get_item_by_name(w_name).attack_boost;
	}

	return std::max(0, atk);
}

void healing_skill(WINDOW* textbox, Ability skill, int index_to_use, int actor_index) {
	int healing = skill.ability_damage + party[actor_index].get_current_magic_attack();
	if (index_to_use == -1) {
		for (Character& chara : party) {
			if (chara.is_alive()) {
				chara.heal(healing);
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s healed %s for %d HP.", party[actor_index].get_name().c_str(), chara.get_name().c_str(), healing); 
				wrefresh(textbox);
				wait_input();
			}
			else {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s cannot be healed.", chara.get_name().c_str()); 
				wrefresh(textbox);
				wait_input();
			}
		}
	}
	else {
		if (party[index_to_use].is_alive()) {
			party[index_to_use].heal(healing);
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s healed %s for %d HP.", party[actor_index].get_name().c_str(), party[index_to_use].get_name().c_str(), healing); 
			wrefresh(textbox);
			wait_input();
		}
		else {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s cannot be healed.", party[index_to_use].get_name().c_str()); 
			wrefresh(textbox);
			wait_input();
		}
		
	}
}

void revive_skill(WINDOW* textbox, Ability skill, int index_to_use, int actor_index) {
	if (index_to_use == -1) {
		for (Character& chara : party) {
			if (!chara.is_alive()) {
				chara.heal(skill.ability_damage);
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s was revived!", chara.get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
			else {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s cannot be revived.", chara.get_name().c_str()); 
				wrefresh(textbox);
				wait_input();
			}
		}
	}
	else {
		if (!party[index_to_use].is_alive()) {
			party[index_to_use].heal(skill.ability_damage);
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was revived!", party[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s cannot be revived.", party[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
	}
}

void cure_status_skill(WINDOW* textbox, Ability skill, int index_to_use) {
	std::string status;
	switch (skill.status) {
		case AbilityStatus::POISON:
			status = "Poison";
			break;
		case AbilityStatus::PARALYSIS:
			status = "Paralysis";
			break;
		case AbilityStatus::SLEEP:
			status = "Sleep";
			break;
		case AbilityStatus::CHARM:
			status = "Charm";
			break;
		case AbilityStatus::MUTE:
			status = "Mute";
			break;
	}
	if (index_to_use == -1) {
		for (Character& chara : party) {
			if (status == chara.get_status()) {
				chara.set_status("Normal");
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s was cured!", chara.get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
			else {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s cannot be cured.", chara.get_name().c_str()); 
				wrefresh(textbox);
				wait_input();
			}
			
		}
	}
	else {
		if (status == party[index_to_use].get_status()) {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was cured!", party[index_to_use].get_name().c_str());
			party[index_to_use].set_status("Normal");
			wrefresh(textbox);
			wait_input();
		}
		else {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s cannot be cured.", party[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
	}
}

void put_status_skill(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies) {
	std::string status;
	switch (skill.status) {
		case AbilityStatus::POISON:
			status = "Poison";
			break;
		case AbilityStatus::PARALYSIS:
			status = "Paralysis";
			break;
		case AbilityStatus::SLEEP:
			status = "Sleep";
			break;
		case AbilityStatus::CHARM:
			status = "Charm";
			break;
		case AbilityStatus::MUTE:
			status = "Mute";
			break;
	}
	if (index_to_use == -1) {
		for (Enemy& enemy : battle_enemies) {
			if (enemy.is_alive() && enemy.get_status() == "Normal" && gen() % 100 <= skill.status_chance) {
				enemy.set_status(status);
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s was affected by %s!", enemy.get_name().c_str(), status.c_str());
				wrefresh(textbox);
				wait_input();
			}
			else {
				if (enemy.is_alive()) {
					wclear(textbox);
					box(textbox, 0, 0);
					mvwprintw(textbox, 2, 2, "%s wasn't affected.", enemy.get_name().c_str());
					wrefresh(textbox);
					wait_input();
				}
			}
		}
	}
	else {
		if (battle_enemies[index_to_use].is_alive() && battle_enemies[index_to_use].get_status() == "Normal" && gen()%100 <= skill.status_chance) {
			battle_enemies[index_to_use].set_status(status);
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was affected by %s!", battle_enemies[index_to_use].get_name().c_str(), status.c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			if (battle_enemies[index_to_use].is_alive()) {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s wasn't affected.", battle_enemies[index_to_use].get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
		}
	}
}

void damaging_skill_to_enemy(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies) {
	for (int i = 0; i < skill.hits; i++) {
		if (index_to_use == -1) {
			for (Enemy& enemy : battle_enemies) {
				damaging_skill_to_single_enemy(textbox, skill, actor_index, enemy);
			}
		}
		else {
			damaging_skill_to_single_enemy(textbox, skill, actor_index, battle_enemies[index_to_use]);
		}
	}
}

void damaging_skill_to_single_enemy(WINDOW* textbox, const Ability& skill, int actor_index, Enemy& enemy) {
	if (!enemy.is_alive()) {
		return;
	}
	bool hit = gen() % 100 <= skill.accuracy;
	bool crit = gen() % 100 <= skill.crit_chance;
	if (hit) {
		int atk_stat = get_atk_stat(skill, actor_index);
		int def_stat;
		if (skill.defending_stat == DefendingStat::DEF) {
			def_stat = enemy.get_current_defense();
		}
		else {
			def_stat = enemy.get_current_magic_resistance();
		}
		int damage = std::max(0, skill.ability_damage + atk_stat - def_stat);
		
		if (crit) {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "It's a critical hit!");
			wrefresh(textbox);
			wait_input();
			damage = damage * 2;
			}
		Affinity aff = enemy.get_affinity(skill.element);
		if (aff == Affinity::WEAK) {
			damage = damage * 2;
		}
		else if (aff == Affinity::RESIST) {
			damage = damage / 2;
		}
		if (enemy.get_defending()) {
			damage = damage / 2;
		}
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s took %d damage!", enemy.get_name().c_str(), damage);
		wrefresh(textbox);
		wait_input();
		enemy.take_damage(damage);

		if (!enemy.is_alive()) {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was defeated!", enemy.get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			if (skill.status != AbilityStatus::NONE) {
				std::string status;
				switch (skill.status) {
					case AbilityStatus::POISON:
						status = "Poison";
						break;
					case AbilityStatus::PARALYSIS:
						status = "Paralysis";
						break;
					case AbilityStatus::SLEEP:
						status = "Sleep";
						break;
					case AbilityStatus::CHARM:
						status = "Charm";
						break;
					case AbilityStatus::MUTE:
						status = "Mute";
						break;
				}
				if (gen() % 100 <= skill.status_chance && enemy.get_status() == "Normal") {
					enemy.set_status(status);
					wclear(textbox);
					box(textbox, 0, 0);
					mvwprintw(textbox, 2, 2, "%s was affected by %s!", enemy.get_name().c_str(), status.c_str());
					wrefresh(textbox);
					wait_input();
				}
			}
		}
	}
	else {
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s avoided the attack!", enemy.get_name().c_str());
		wrefresh(textbox);
		wait_input();
	}
}


int get_atk_stat(Ability skill, int actor_index) {
	switch (skill.attacking_stat) {
		case AttackingStat::HP:
			return party[actor_index].get_hp();
		case AttackingStat::MP:
			return party[actor_index].get_mp();
		case AttackingStat::ATK:
			return party[actor_index].get_current_attack();
		case AttackingStat::DEF:
			return party[actor_index].get_current_defense();
		case AttackingStat::MAG:
			return party[actor_index].get_current_magic_attack();
		case AttackingStat::RES:
			return party[actor_index].get_current_magic_resistance();
		case AttackingStat::SPD:
			return party[actor_index].get_current_speed();
		case AttackingStat::LCK:
			return party[actor_index].get_current_luck();
		default:
			return 0;
	}
}

template <typename T>
void apply_buff_deltas(T& target, const Ability& skill) {
    if (skill.buff_atk != 0) target.modify_attack(skill.buff_atk);
    if (skill.buff_def != 0) target.modify_defense(skill.buff_def);
    if (skill.buff_mag != 0) target.modify_magic_attack(skill.buff_mag);
    if (skill.buff_res != 0) target.modify_magic_resistance(skill.buff_res);
    if (skill.buff_spd != 0) target.modify_speed(skill.buff_spd);
}

bool buff_is_positive(const Ability& skill) {
    if (skill.buff_atk != 0) return skill.buff_atk > 0;
    if (skill.buff_def != 0) return skill.buff_def > 0;
    if (skill.buff_mag != 0) return skill.buff_mag > 0;
    if (skill.buff_res != 0) return skill.buff_res > 0;
    if (skill.buff_spd != 0) return skill.buff_spd > 0;
    return true;
}

std::string buff_effect_text(const Ability& skill) {
    std::string out;
    auto add = [&](const char* n) {
        if (!out.empty()) out += " and ";
        out += n;
    };
    if (skill.buff_atk != 0) add("Attack");
    if (skill.buff_def != 0) add("Defense");
    if (skill.buff_mag != 0) add("Magic");
    if (skill.buff_res != 0) add("Resistance");
    if (skill.buff_spd != 0) add("Speed");
    return out;
}


void buff_skill_player(WINDOW* textbox, Ability skill, int index_to_use) {
    auto apply_to = [&](Character& target) {
        if (!target.is_alive()) {
        	return;
        }
        apply_buff_deltas(target, skill);
        wclear(textbox);
        box(textbox, 0, 0);
        mvwprintw(textbox, 2, 2, "%s's %s %s!", target.get_name().c_str(), buff_effect_text(skill).c_str(), buff_is_positive(skill) ? "rose" : "fell");
        wrefresh(textbox);
        wait_input();
    };

    if (index_to_use == -1) {
        for (Character& member : party) {
        	apply_to(member);
        }
    }
    else {
        apply_to(party[index_to_use]);
    }
}

void buff_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies) {
    auto apply_to = [&](Enemy& target) {
	    if (!target.is_alive()) {
	    	return;
	    }
	    apply_buff_deltas(target, skill);
	    wclear(textbox);
	    box(textbox, 0, 0);
	    mvwprintw(textbox, 2, 2, "%s's %s %s!", target.get_name().c_str(), buff_effect_text(skill).c_str(), buff_is_positive(skill) ? "rose" : "fell");
	    wrefresh(textbox);
	    wait_input();
    };

    if (index_to_use == -1) {
        for (Enemy& enemy : battle_enemies) 
        {
       		apply_to(enemy);
        }
    }
    else {
        apply_to(battle_enemies[index_to_use]);
    }
}

int get_atk_stat_enemy(Ability skill, const Enemy& attacker) {
	switch (skill.attacking_stat) {
		case AttackingStat::HP:
			return attacker.get_hp();
		case AttackingStat::MP:
			return attacker.get_mp();
		case AttackingStat::ATK:
			return attacker.get_current_attack();
		case AttackingStat::DEF:
			return attacker.get_current_defense();
		case AttackingStat::MAG:
			return attacker.get_current_magic_attack();
		case AttackingStat::RES:
			return attacker.get_current_magic_resistance();
		case AttackingStat::SPD:
			return attacker.get_current_speed();
		case AttackingStat::LCK:
			return attacker.get_current_luck();
		default:
			return 0;
	}
}

void healing_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies) {
	int healing = skill.ability_damage + battle_enemies[actor_index].get_current_magic_attack();
	if (index_to_use == -1) {
		for (Enemy& ally : battle_enemies) {
			if (ally.is_alive()) {
				ally.heal(healing);
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s healed %s for %d HP.", battle_enemies[actor_index].get_name().c_str(), ally.get_name().c_str(), healing);
				wrefresh(textbox);
				wait_input();
			}
			else {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s cannot be healed.", ally.get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
		}
	}
	else {
		if (battle_enemies[index_to_use].is_alive()) {
			battle_enemies[index_to_use].heal(healing);
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s healed %s for %d HP.", battle_enemies[actor_index].get_name().c_str(), battle_enemies[index_to_use].get_name().c_str(), healing);
			wrefresh(textbox);
			wait_input();
		}
		else {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s cannot be healed.", battle_enemies[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
	}
}

void cure_status_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies) {
	std::string status;
	switch (skill.status) {
		case AbilityStatus::POISON:
			status = "Poison";
			break;
		case AbilityStatus::PARALYSIS:
			status = "Paralysis";
			break;
		case AbilityStatus::SLEEP:
			status = "Sleep";
			break;
		case AbilityStatus::CHARM:
			status = "Charm";
			break;
		case AbilityStatus::MUTE:
			status = "Mute";
			break;
	}
	if (index_to_use == -1) {
		for (Enemy& ally : battle_enemies) {
			if (ally.get_status() == status) {
				ally.set_status("Normal");
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s was cured!", ally.get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
			else {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s cannot be cured.", ally.get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
		}
	}
	else {
		if (battle_enemies[index_to_use].get_status() == status) {
			battle_enemies[index_to_use].set_status("Normal");
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was cured!", battle_enemies[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s cannot be cured.", battle_enemies[index_to_use].get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
	}
}

void put_status_skill_to_player(WINDOW* textbox, Ability skill, int index_to_use) {
	std::string status;
	switch (skill.status) {
		case AbilityStatus::POISON:
			status = "Poison";
			break;
		case AbilityStatus::PARALYSIS:
			status = "Paralysis";
			break;
		case AbilityStatus::SLEEP:
			status = "Sleep";
			break;
		case AbilityStatus::CHARM:
			status = "Charm";
			break;
		case AbilityStatus::MUTE:
			status = "Mute";
			break;
	}
	if (index_to_use == -1) {
		for (Character& member : party) {
			if (member.is_alive() && member.get_status() == "Normal" && gen() % 100 <= skill.status_chance) {
				member.set_status(status);
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s was affected by %s!", member.get_name().c_str(), status.c_str());
				wrefresh(textbox);
				wait_input();
			}
			else {
				if (member.is_alive()) {
					wclear(textbox);
					box(textbox, 0, 0);
					mvwprintw(textbox, 2, 2, "%s wasn't affected.", member.get_name().c_str());
					wrefresh(textbox);
					wait_input();
				}
			}
		}
	}
	else {
		if (party[index_to_use].is_alive() && party[index_to_use].get_status() == "Normal" && gen() % 100 <= skill.status_chance) {
			party[index_to_use].set_status(status);
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was affected by %s!", party[index_to_use].get_name().c_str(), status.c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			if (party[index_to_use].is_alive()) {
				wclear(textbox);
				box(textbox, 0, 0);
				mvwprintw(textbox, 2, 2, "%s wasn't affected.", party[index_to_use].get_name().c_str());
				wrefresh(textbox);
				wait_input();
			}
		}
	}
}

void damaging_skill_to_single_player(WINDOW* textbox, const Ability& skill, const Enemy& attacker, Character& member) {
	if (!member.is_alive()) {
		return;
	}
	bool hit = gen() % 100 <= skill.accuracy;
	bool crit = gen() % 100 <= skill.crit_chance;
	if (hit) {
		int atk_stat = get_atk_stat_enemy(skill, attacker);
		int def_stat;
		if (skill.defending_stat == DefendingStat::DEF) {
			def_stat = member.get_current_defense();
		}
		else {
			def_stat = member.get_current_magic_resistance();
		}
		int damage = std::max(0, skill.ability_damage + atk_stat - def_stat);

		if (crit) {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "It's a critical hit!");
			wrefresh(textbox);
			wait_input();
			damage = damage * 2;
		}
		if (member.get_defending()) {
			damage = damage / 2;
		}
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s took %d damage!", member.get_name().c_str(), damage);
		wrefresh(textbox);
		wait_input();
		member.take_damage(damage);

		if (!member.is_alive()) {
			wclear(textbox);
			box(textbox, 0, 0);
			mvwprintw(textbox, 2, 2, "%s was defeated!", member.get_name().c_str());
			wrefresh(textbox);
			wait_input();
		}
		else {
			if (skill.status != AbilityStatus::NONE) {
				std::string status;
				switch (skill.status) {
					case AbilityStatus::POISON:
						status = "Poison";
						break;
					case AbilityStatus::PARALYSIS:
						status = "Paralysis";
						break;
					case AbilityStatus::SLEEP:
						status = "Sleep";
						break;
					case AbilityStatus::CHARM:
						status = "Charm";
						break;
					case AbilityStatus::MUTE:
						status = "Mute";
						break;
				}
				if (gen() % 100 <= skill.status_chance && member.get_status() == "Normal") {
					member.set_status(status);
					wclear(textbox);
					box(textbox, 0, 0);
					mvwprintw(textbox, 2, 2, "%s was affected by %s!", member.get_name().c_str(), status.c_str());
					wrefresh(textbox);
					wait_input();
				}
			}
		}
	}
	else {
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s avoided the attack!", member.get_name().c_str());
		wrefresh(textbox);
		wait_input();
	}
}

void damaging_skill_to_player(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies) {
	for (int i = 0; i < skill.hits; i++) {
		if (index_to_use == -1) {
			for (Character& member : party) {
				damaging_skill_to_single_player(textbox, skill, battle_enemies[actor_index], member);
			}
		}
		else {
			damaging_skill_to_single_player(textbox, skill, battle_enemies[actor_index], party[index_to_use]);
		}
	}
}

bool enemy_use_skill(WINDOW* textbox, int actor_index, std::vector<Enemy>& battle_enemies) {
	if (battle_enemies[actor_index].get_status() == "Mute") {
		wclear(textbox);
		box(textbox, 0, 0);
		mvwprintw(textbox, 2, 2, "%s is Muted!", battle_enemies[actor_index].get_name().c_str());
		wrefresh(textbox);
		wait_input();
		return false;
	}

	std::vector<int> usable_skills;
	for (int i = 0; i < (int)battle_enemies[actor_index].get_ability_ids().size(); i++) {
		Ability skill = get_ability_by_id(battle_enemies[actor_index].get_ability_ids()[i]);
		if (skill.id == 0) {
			continue;
		}
		if (skill.type == AbilityType::REVIVE || skill.type == AbilityType::UTILITIES) {
			continue;
		}
		if (skill.type == AbilityType::HEALING) {
			bool someone_hurt = false;
			for (Enemy& ally : battle_enemies) {
				if (ally.is_alive() && ally.get_hp() < ally.get_max_hp()) {
					someone_hurt = true;
				}
			}
			if (!someone_hurt) {
				continue;
			}
		}
		if (skill.cost_type == AbilityCost::HP && skill.cost > battle_enemies[actor_index].get_hp()) {
			continue;
		}
		if (skill.cost_type == AbilityCost::MP && skill.cost > battle_enemies[actor_index].get_mp()) {
			continue;
		}
		usable_skills.push_back(skill.id);
	}
	if (usable_skills.empty()) {
		return false;
	}

	int chosen_id = usable_skills[gen() % usable_skills.size()];
	Ability skill = get_ability_by_id(chosen_id);

	if (skill.cost_type == AbilityCost::HP) {
		battle_enemies[actor_index].take_nonlethal_damage(skill.cost);
	}
	else {
		battle_enemies[actor_index].use_mp(skill.cost);
	}

	wclear(textbox);
	box(textbox, 0, 0);
	mvwprintw(textbox, 2, 2, "%s used %s!", battle_enemies[actor_index].get_name().c_str(), skill.name.c_str());
	wrefresh(textbox);
	wait_input();

	int index_to_use = 0;
	if (skill.target_number == AbilityTargetNumber::ALL) {
		index_to_use = -1;
	}
	else if (skill.target_type == AbilityTargetType::PLAYER) {
		bool found = false;
		do {
			index_to_use = gen() % battle_enemies.size();
			if (battle_enemies[index_to_use].is_alive()) {
				if (skill.type != AbilityType::HEALING || battle_enemies[index_to_use].get_hp() < battle_enemies[index_to_use].get_max_hp()) {
					found = true;
				}
			}
		} while (!found);
	}
	else {
		bool found = false;
		do {
			index_to_use = gen() % party.size();
			if (party[index_to_use].is_alive()) {
				found = true;
			}
		} while (!found);
	}

	if (skill.target_type == AbilityTargetType::PLAYER) {
		switch (skill.type) {
			case AbilityType::HEALING:
				healing_skill_enemy(textbox, skill, index_to_use, actor_index, battle_enemies);
				break;
			case AbilityType::CURE_STATUS:
				cure_status_skill_enemy(textbox, skill, index_to_use, battle_enemies);
				break;
			case AbilityType::BUFF:
				buff_skill_enemy(textbox, skill, index_to_use, battle_enemies);
				break;
			case AbilityType::REVIVE:
			case AbilityType::PUT_STATUS:
			case AbilityType::DAMAGING:
			case AbilityType::UTILITIES:
				break;
		}
	}
	else {
		switch (skill.type) {
			case AbilityType::DAMAGING:
				damaging_skill_to_player(textbox, skill, index_to_use, actor_index, battle_enemies);
				break;
			case AbilityType::PUT_STATUS:
				put_status_skill_to_player(textbox, skill, index_to_use);
				break;
			case AbilityType::BUFF:
				buff_skill_player(textbox, skill, index_to_use);
				break;
			case AbilityType::REVIVE:
			case AbilityType::HEALING:
			case AbilityType::CURE_STATUS:
			case AbilityType::UTILITIES:
				break;
		}
	}
	return true;
}


