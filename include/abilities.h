#pragma once

#include <string>
#include <vector>

inline constexpr int MAX_BUFF_STAGES = 5;
inline constexpr int BUFF_STAGE_PCT = 40; 

enum class AbilityType {
	HEALING, REVIVE, CURE_STATUS, PUT_STATUS, DAMAGING, BUFF, UTILITIES
};

enum class AbilityElement {
	PHYSICAL, GUN, FIRE, THUNDER, WIND, ICE, ALMIGHTY, LIGHT, DARK
};

enum class AbilityStatus {
	NONE, POISON, PARALYSIS, SLEEP, CHARM, MUTE
};

enum class AbilityTargetNumber {
	SINGLE, ALL
};

enum class AbilityTargetType {
	PLAYER, ENEMY
};

enum class AbilityCost {
	HP, MP
};

enum class AttackingStat {
	HP, MP, ATK, DEF, MAG, RES, SPD, LCK
};

enum class DefendingStat {
	DEF, RES
};

struct Ability {
	int id = 0;
	std::string name = "";
	std::string desc = "";

	AbilityType type = AbilityType::HEALING;
	AbilityElement element = AbilityElement::PHYSICAL;
	AbilityStatus status = AbilityStatus::NONE;
	int status_chance = 0;
	AbilityTargetNumber target_number = AbilityTargetNumber::SINGLE;
	AbilityTargetType target_type = AbilityTargetType::ENEMY;
	int ability_damage = 20;
	int hits = 1;
	int accuracy = 100;
	int crit_chance = 5;
	AbilityCost cost_type = AbilityCost::MP;
	int cost = 5;
	AttackingStat attacking_stat = AttackingStat::ATK;
	DefendingStat defending_stat = DefendingStat::DEF;
	bool usable_outside_battle = false;
	// stadiums: +1, +2, ecc.
	int buff_atk = 0;
	int buff_def = 0;
	int buff_mag = 0;
	int buff_res = 0;
	int buff_spd = 0;
};

inline std::vector<Ability> ability_db = {
    // --- HEALING, REVIVE & CURE (1-9) ---
    {
        .id = 1, .name = "Dia", .desc = "Slightly restores HP to one ally.",
        .type = AbilityType::HEALING, .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 40, .cost_type = AbilityCost::MP, .cost = 3,
        .attacking_stat = AttackingStat::MAG, .usable_outside_battle = true
    },
    {
        .id = 2, .name = "Diarama", .desc = "Moderately restores HP to one ally.",
        .type = AbilityType::HEALING, .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 120, .cost_type = AbilityCost::MP, .cost = 7,
        .attacking_stat = AttackingStat::MAG, .usable_outside_battle = true
    },
    {
        .id = 3, .name = "Media", .desc = "Slightly restores HP to the whole party.",
        .type = AbilityType::HEALING, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 40, .cost_type = AbilityCost::MP, .cost = 8,
        .attacking_stat = AttackingStat::MAG, .usable_outside_battle = true
    },
    {
        .id = 4, .name = "Recarm", .desc = "Revives one fallen ally with 50% HP.",
        .type = AbilityType::REVIVE, .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 50, .cost_type = AbilityCost::MP, .cost = 12,
        .usable_outside_battle = true
    },
    {
        .id = 5, .name = "Patra", .desc = "Cures status ailments on one ally.",
        .type = AbilityType::CURE_STATUS, .status = AbilityStatus::NONE,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 5,
        .usable_outside_battle = true
    },

    // --- PHYSICAL & GUN (10-19) ---
    {
        .id = 10, .name = "Lunge", .desc = "Light physical attack to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::PHYSICAL,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 35, .hits = 1, .accuracy = 95, .crit_chance = 10,
        .cost_type = AbilityCost::HP, .cost = 6,
        .attacking_stat = AttackingStat::ATK, .defending_stat = DefendingStat::DEF
    },
    {
        .id = 11, .name = "Heat Wave", .desc = "Light physical attack to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::PHYSICAL,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 30, .hits = 1, .accuracy = 90, .crit_chance = 5,
        .cost_type = AbilityCost::HP, .cost = 12,
        .attacking_stat = AttackingStat::ATK, .defending_stat = DefendingStat::DEF
    },
    {
        .id = 12, .name = "Rapid Shot", .desc = "Fires 3 quick shots at one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::GUN,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 20, .hits = 3, .accuracy = 85, .crit_chance = 10,
        .cost_type = AbilityCost::HP, .cost = 8,
        .attacking_stat = AttackingStat::ATK, .defending_stat = DefendingStat::DEF
    },
    {
        .id = 13, .name = "Lucky Punch", .desc = "Weak physical hit with very high crit rate.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::PHYSICAL,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 15, .hits = 1, .accuracy = 85, .crit_chance = 40,
        .cost_type = AbilityCost::HP, .cost = 5,
        .attacking_stat = AttackingStat::ATK, .defending_stat = DefendingStat::DEF
    },

    // --- ELEMENTAL MAGIC (20-39) ---
    {
        .id = 20, .name = "Agi", .desc = "Light Fire damage to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::FIRE,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 35, .cost_type = AbilityCost::MP, .cost = 4,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 21, .name = "Maragi", .desc = "Light Fire damage to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::FIRE,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 30, .cost_type = AbilityCost::MP, .cost = 10,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 22, .name = "Bufu", .desc = "Light Ice damage to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::ICE,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 35, .cost_type = AbilityCost::MP, .cost = 4,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 23, .name = "Mabufu", .desc = "Light Ice damage to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::ICE,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 30, .cost_type = AbilityCost::MP, .cost = 10,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 24, .name = "Zio", .desc = "Light Thunder damage to one enemy. May Paralyze.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::THUNDER,
        .status = AbilityStatus::PARALYSIS, .status_chance = 15,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 35, .cost_type = AbilityCost::MP, .cost = 4,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 25, .name = "Mazio", .desc = "Light Thunder damage to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::THUNDER,
        .status = AbilityStatus::PARALYSIS, .status_chance = 10,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 30, .cost_type = AbilityCost::MP, .cost = 10,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 26, .name = "Zan", .desc = "Light Wind damage to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::WIND,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 35, .cost_type = AbilityCost::MP, .cost = 4,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 27, .name = "Mazan", .desc = "Light Wind damage to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::WIND,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 30, .cost_type = AbilityCost::MP, .cost = 10,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 28, .name = "Megido", .desc = "Medium Almighty damage to all enemies.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::ALMIGHTY,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 65, .cost_type = AbilityCost::MP, .cost = 18,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 29, .name = "Hama", .desc = "Light-based attack to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::LIGHT,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 50, .accuracy = 75, .cost_type = AbilityCost::MP, .cost = 6,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 30, .name = "Mudo", .desc = "Dark-based attack to one enemy.",
        .type = AbilityType::DAMAGING, .element = AbilityElement::DARK,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 50, .accuracy = 75, .cost_type = AbilityCost::MP, .cost = 6,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },

    // --- STATUS AILMENTS (40-49) ---
    {
        .id = 40, .name = "Poisma", .desc = "Inflicts Poison on one enemy.",
        .type = AbilityType::PUT_STATUS, .element = AbilityElement::DARK,
        .status = AbilityStatus::POISON, .status_chance = 70,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 4,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 41, .name = "Dormina", .desc = "Puts all enemies to Sleep.",
        .type = AbilityType::PUT_STATUS, .element = AbilityElement::DARK,
        .status = AbilityStatus::SLEEP, .status_chance = 55,
        .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 7,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 42, .name = "Marin Karin", .desc = "Inflicts Charm on one enemy.",
        .type = AbilityType::PUT_STATUS, .element = AbilityElement::DARK,
        .status = AbilityStatus::CHARM, .status_chance = 60,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 6,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },
    {
        .id = 43, .name = "Makajama", .desc = "Inflicts Mute on one enemy.",
        .type = AbilityType::PUT_STATUS, .element = AbilityElement::DARK,
        .status = AbilityStatus::MUTE, .status_chance = 65,
        .target_number = AbilityTargetNumber::SINGLE, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 5,
        .attacking_stat = AttackingStat::MAG, .defending_stat = DefendingStat::RES
    },

    // --- BUFFS & DEBUFFS (50-59) ---
    {
        .id = 50, .name = "Tarukaja", .desc = "Raises party Attack in battle.",
        .type = AbilityType::BUFF, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 8,
        .buff_atk = 1
    },
    {
        .id = 51, .name = "Rakukaja", .desc = "Raises party Defense in battle.",
        .type = AbilityType::BUFF, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 8,
        .buff_def = 1
    },
    {
        .id = 52, .name = "Sukukaja", .desc = "Raises party Speed in battle.",
        .type = AbilityType::BUFF, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 8,
        .buff_spd = 1
    },
    {
        .id = 53, .name = "Tarunda", .desc = "Lowers all enemies' Attack.",
        .type = AbilityType::BUFF, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 8,
        .buff_atk = -1
    },
    {
        .id = 54, .name = "Rakunda", .desc = "Lowers all enemies' Defense.",
        .type = AbilityType::BUFF, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::ENEMY,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 8,
        .buff_def = -1
    },

    // --- UTILITIES (60+) ---
    {
        .id = 60, .name = "Estoma", .desc = "Repels weaker enemies for a while.",
        .type = AbilityType::UTILITIES, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 10,
        .usable_outside_battle = true
    },
    {
        .id = 61, .name = "Traesto", .desc = "Teleports the party out of the dungeon.",
        .type = AbilityType::UTILITIES, .target_number = AbilityTargetNumber::ALL, .target_type = AbilityTargetType::PLAYER,
        .ability_damage = 0, .cost_type = AbilityCost::MP, .cost = 12,
        .usable_outside_battle = true
    }
};

inline Ability get_ability_by_id(int id) {
    for (const auto& ab : ability_db) {
        if (ab.id == id) return ab;
    }
    return Ability{};
}
