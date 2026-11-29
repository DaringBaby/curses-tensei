#pragma once
#include <vector>
#include "character.h"
#include "player_vars.h"
#include "gui.h"
#include "curses.h"
#include "enemy.h"


void start_battle();
void battle(std::vector<Enemy> battle_enemies);
