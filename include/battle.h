#pragma once
#include <vector>
#include <random>
#include <algorithm>
#include "character.h"
#include "player_vars.h"
#include "gui.h"
#include <ncurses.h>
#include "enemy.h"

struct TurnActor {
	bool is_player;
	int index;
	int spd;	
};


void start_battle();
void battle(std::vector<Enemy>& battle_enemies);
std::vector<TurnActor> get_turn_order(std::vector<Enemy> battle_enemies);
void wait_input();
void set_battle_textbox(WINDOW* textbox, std::string text);

void normal_attack(const Character& attacker, Enemy& defender, WINDOW* textbox);
void normal_attack(const Enemy& attacker, Character& defender, WINDOW* textbox);
void normal_attack(const Enemy& attacker, Enemy& defender, WINDOW* textbox);
void normal_attack(const Character& attacker, Character& defender, WINDOW* textbox);
void gun_attack(const Character& attacker, Enemy& defender, WINDOW* textbox);
int melee_attack_power(const Character& attacker);
int gun_attack_power(const Character& attacker);
void healing_skill(WINDOW* textbox, Ability skill, int index_to_use, int actor_index);
void healing_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies);
void cure_status_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies);
void revive_skill(WINDOW* textbox, Ability skill, int index_to_use, int actor_index);
void cure_status_skill(WINDOW* textbox, Ability skill, int index_to_use);
void put_status_skill(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies);
void put_status_skill_to_player(WINDOW* textbox, Ability skill, int index_to_use);
void damaging_skill_to_single_enemy(WINDOW* textbox, const Ability& skill, int actor_index, Enemy& enemy);
void damaging_skill_to_enemy(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies);
void damaging_skill_to_single_player(WINDOW* textbox, const Ability& skill, const Enemy& attacker, Character& member);
void damaging_skill_to_player(WINDOW* textbox, Ability skill, int index_to_use, int actor_index, std::vector<Enemy>& battle_enemies);
void buff_skill_player(WINDOW* textbox, Ability skill, int index_to_use);
void buff_skill_enemy(WINDOW* textbox, Ability skill, int index_to_use, std::vector<Enemy>& battle_enemies);
bool enemy_use_skill(WINDOW* textbox, int actor_index, std::vector<Enemy>& battle_enemies);
bool check_team_loss();
bool check_enemy_loss(std::vector<Enemy> battle_enemies);
int get_atk_stat(Ability skill, int actor_index);
int get_atk_stat_enemy(Ability skill, const Enemy& attacker);
extern std::mt19937 gen;
