#pragma once
#include "events_system.h"
#include <array>
#include <string>
#include <vector>

inline constexpr int MAP_H = 10;
inline constexpr int MAP_W = 10;

struct Map {
	std::string name;
	int id;
	std::array<std::array<int, MAP_W>, MAP_H> minimap;
	std::vector<Event> events;
};

inline Map map_1 = {
	"Test Map",
	0,
	{{
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
		{1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
		{1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
		{1, 1, 1, 1, 0, 1, 1, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 1, 1, 1, 1, 1, 1, 2, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	}},
	{
		{1, 8, 8, "Chest", EventType::CHEST, WarpType::NONE, true, 0, 0, 0, std::optional<Chest>{Chest{false, 52}}},
		{2, 1, 8, "Chest", EventType::CHEST, WarpType::NONE, true, 0, 0, 0, std::optional<Chest>{Chest{false, 3}}},
		{3, 2, 1, "Woman", EventType::PERSON, WarpType::NONE, true, 0, 0, 0}
	}
};

// TODO: FINIRE
