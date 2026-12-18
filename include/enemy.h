#pragma once

#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include "abilities.h"

enum class Affinity {
    NORMAL, WEAK, RESIST
};

class Enemy {
private:
    int id;
    std::string name;
    int level;
    std::string status;

    int hp;
    int max_hp;
    int mp;
    int max_mp;

	bool is_defending = false;

    int attack;
    int defense;
    int magic_attack;
    int magic_resistance;
    int speed;
    int luck;


    int current_attack;
    int current_defense;
    int current_magic_attack;
    int current_magic_resistance;
    int current_speed;
    int current_luck;

	int buff_attack_stages = 0;
    int buff_defense_stages = 0;
    int buff_magic_attack_stages = 0;
    int buff_magic_resistance_stages = 0;
    int buff_speed_stages = 0;
    int buff_luck_stages = 0;

    int exp_reward;
    int money_reward;
    int drop_item_id;
    int drop_chance;

    std::vector<int> ability_ids;
    std::array<Affinity, 9> affinities;
    std::vector<std::string> sprite;

public:
    Enemy(int enemy_id = 0, std::string enemy_name = "Unknown", int lvl = 1,
          int m_hp = 30, int m_mp = 10,
          int atk = 8, int def = 8, int mag = 8, int res = 8, int spd = 8, int lck = 8,
          int exp = 15, int money = 20, int drop_id = 0, int drop_ch = 0,
          std::vector<int> skills = {},
          std::array<Affinity, 9> aff = {
              Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL,
              Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL,
              Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL
          },
          std::vector<std::string> ascii_art = {})
        : id(enemy_id), name(enemy_name), level(lvl), status("Normal"),
          hp(m_hp), max_hp(m_hp), mp(m_mp), max_mp(m_mp),
          attack(atk), defense(def), magic_attack(mag), magic_resistance(res),
          speed(spd), luck(lck),
          current_attack(atk), current_defense(def), current_magic_attack(mag),
          current_magic_resistance(res), current_speed(spd), current_luck(lck),
          exp_reward(exp), money_reward(money), drop_item_id(drop_id), drop_chance(drop_ch),
          ability_ids(skills), affinities(aff), sprite(ascii_art) {}

    int get_id() const { return id; }
    std::string get_name() const { return name; }
    int get_level() const { return level; }
    std::string get_status() const { return status; }

    int get_hp() const { return hp; }
    int get_max_hp() const { return max_hp; }
    int get_mp() const { return mp; }
    int get_max_mp() const { return max_mp; }

    int get_current_attack() const { return current_attack; }
    int get_current_defense() const { return current_defense; }
    int get_current_magic_attack() const { return current_magic_attack; }
    int get_current_magic_resistance() const { return current_magic_resistance; }
    int get_current_speed() const { return current_speed; }
    int get_current_luck() const { return current_luck; }

    int get_exp_reward() const { return exp_reward; }
    int get_money_reward() const { return money_reward; }
    int get_drop_item_id() const { return drop_item_id; }
    int get_drop_chance() const { return drop_chance; }

    const std::vector<int>& get_ability_ids() const { return ability_ids; }
    const std::vector<std::string>& get_sprite() const { return sprite; }

    Affinity get_affinity(AbilityElement elem) const {
        return affinities[static_cast<int>(elem)];
    }

    void set_status(const std::string& new_status) { status = new_status; }

    bool is_alive() const { return hp > 0; }
	bool get_defending() {return is_defending; }
	void set_defending(bool def) { is_defending = def; }
    void take_damage(int dmg) { hp = std::max(0, hp - dmg); }
	void take_nonlethal_damage(int dmg) { hp = std::max(1, hp-dmg);}
    void heal(int amount) { hp = std::min(max_hp, hp + amount); }

    bool use_mp(int amount) {
        if (mp < amount) return false;
        mp -= amount;
        return true;
    }

    static int clamp_stages(int stages) {
        return std::clamp(stages, -MAX_BUFF_STAGES, MAX_BUFF_STAGES);
    }

    static int apply_stages(int base, int stages) {
        return std::max(1, base + base * stages * BUFF_STAGE_PCT / 100);
    }

    void modify_attack(int stages) {
        buff_attack_stages = clamp_stages(buff_attack_stages + stages);
        recalc_combat_stats();
    }
    void modify_defense(int stages) {
        buff_defense_stages = clamp_stages(buff_defense_stages + stages);
        recalc_combat_stats();
    }
    void modify_magic_attack(int stages) {
        buff_magic_attack_stages = clamp_stages(buff_magic_attack_stages + stages);
        recalc_combat_stats();
    }
    void modify_magic_resistance(int stages) {
        buff_magic_resistance_stages = clamp_stages(buff_magic_resistance_stages + stages);
        recalc_combat_stats();
    }
    void modify_speed(int stages) {
        buff_speed_stages = clamp_stages(buff_speed_stages + stages);
        recalc_combat_stats();
    }
    void modify_luck(int stages) {
        buff_luck_stages = clamp_stages(buff_luck_stages + stages);
        recalc_combat_stats();
    }

    void recalc_combat_stats() {
        current_attack           = apply_stages(attack, buff_attack_stages);
        current_defense          = apply_stages(defense, buff_defense_stages);
        current_magic_attack     = apply_stages(magic_attack, buff_magic_attack_stages);
        current_magic_resistance = apply_stages(magic_resistance, buff_magic_resistance_stages);
        current_speed            = apply_stages(speed, buff_speed_stages);
        current_luck             = apply_stages(luck, buff_luck_stages);
    }

    void reset_combat_stats() {
        buff_attack_stages = buff_defense_stages = buff_magic_attack_stages = 0;
        buff_magic_resistance_stages = buff_speed_stages = buff_luck_stages = 0;
        recalc_combat_stats();
    }
};

inline std::vector<Enemy> enemy_db = {
    Enemy(
        1, "Slime", 1,
        35, 10,
        9, 10, 5, 6, 6, 5,
        15, 20, 1, 25,
        {10, 40},
        {
            Affinity::RESIST, Affinity::NORMAL, Affinity::WEAK,
            Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL,
            Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL
        },
        {
            "   _____   ",
            "  /     \\  ",
            " | o   o | ",
            " |  ---  | ",
            " ~~~~~~~~~ "
        }
    ),
    Enemy(
        2, "Pixie", 2,
        28, 30,
        6, 7, 13, 12, 12, 10,
        22, 30, 5, 20,
        {1, 24, 26},
        {
            Affinity::NORMAL, Affinity::WEAK, Affinity::NORMAL,
            Affinity::RESIST, Affinity::NORMAL, Affinity::NORMAL,
            Affinity::NORMAL, Affinity::NORMAL, Affinity::WEAK
        },
        {
            "  \\  o  /  ",
            "   \\/|\\/   ",
            "    / \\    "
        }
    ),
    Enemy(
        3, "Jack Frost", 4,
        55, 40,
        10, 10, 15, 13, 11, 12,
        40, 55, 26, 30,
        {22, 23, 52},
        {
            Affinity::NORMAL, Affinity::NORMAL, Affinity::WEAK,
            Affinity::NORMAL, Affinity::NORMAL, Affinity::RESIST,
            Affinity::NORMAL, Affinity::NORMAL, Affinity::NORMAL
        },
        {
            "    /\\     ",
            "   (oo)    ",
            "  /|  |\\   ",
            "   (  )    "
        }
    )
};

inline Enemy get_enemy_by_id(int id) {
    for (const auto& e : enemy_db) {
        if (e.get_id() == id) return e;
    }
    return Enemy{};
}
