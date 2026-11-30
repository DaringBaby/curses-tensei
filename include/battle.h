#pragma once
#include <vector>
#include "character.h"
#include "player_vars.h"
#include "gui.h"
#include "curses.h"
#include "enemy.h"

struct TurnActor {
	bool is_player;
	int index;
	int spd;	
};

void start_battle();
void battle(std::vector<Enemy> battle_enemies);
std::vector<TurnActor> get_turn_order(std::vector<Enemy> battle_enemies);
