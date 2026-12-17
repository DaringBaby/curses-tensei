#pragma once

#include <string>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "abilities.h"

class Character {
private:
    std::string name;
    int level;
    int exp;
    int exp_to_next_level;

    std::string status;     // Normal, Poison, Paralysis, Sleep, Charm, Mute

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

    std::string weapon;
    std::string gun;
    std::string bullet;
    std::string head;
    std::string body;
    std::string gloves;
    std::string legs;
    std::vector<Ability> abilities;

public:
    Character(std::string char_name = "Hero", int start_level = 1)
        : name(char_name), level(start_level), exp(0), exp_to_next_level(100),
          status("None"), hp(50), max_hp(50), mp(20), max_mp(20),
          attack(10), defense(10), magic_attack(10), magic_resistance(10),
          speed(10), luck(10),
          current_attack(10), current_defense(10), current_magic_attack(10),
          current_magic_resistance(10), current_speed(10), current_luck(10),
          weapon("None"), gun("None"), bullet("None"), head("None"), body("None"),
          gloves("None"), legs("None") {}

    std::string get_name() const { return name; }
    int get_level() const { return level; }
    int get_exp() const { return exp; }
    int get_exp_to_next_level() const { return exp_to_next_level; }
    std::string get_status() const { return status; }

    int get_hp() const { return hp; }
    int get_max_hp() const { return max_hp; }
    int get_mp() const { return mp; }
    int get_max_mp() const { return max_mp; }

	bool get_defending() const {return is_defending; }

    int get_attack() const { return attack; }
    int get_defense() const { return defense; }
    int get_magic_attack() const { return magic_attack; }
    int get_magic_resistance() const { return magic_resistance; }
    int get_speed() const { return speed; }
    int get_luck() const { return luck; }

    int get_current_attack() const { return current_attack; }
    int get_current_defense() const { return current_defense; }
    int get_current_magic_attack() const { return current_magic_attack; }
    int get_current_magic_resistance() const { return current_magic_resistance; }
    int get_current_speed() const { return current_speed; }
    int get_current_luck() const { return current_luck; }
	
    std::string get_weapon() const { return weapon; }
    std::string get_gun() const { return gun; }
    std::string get_bullet() const { return bullet; }
    std::string get_head() const { return head; }
    std::string get_body() const { return body; }
    std::string get_gloves() const { return gloves; }
    std::string get_legs() const { return legs; }
	const std::vector<Ability>& get_abilities() const { return abilities; }

	
    void set_name(const std::string& new_name) { name = new_name; }
    void set_status(const std::string& new_status) { status = new_status; }

	void set_defending(bool def) { is_defending = def; }

    void set_attack(int val) { attack = val; current_attack = val; }
    void set_defense(int val) { defense = val; current_defense = val; }
    void set_magic_attack(int val) { magic_attack = val; current_magic_attack = val; }
    void set_magic_resistance(int val) { magic_resistance = val; current_magic_resistance = val; }
    void set_speed(int val) { speed = val; current_speed = val; }
    void set_luck(int val) { luck = val; current_luck = val; }

    void set_weapon(const std::string& item) { weapon = item; }
    void set_gun(const std::string& item) { gun = item; }
    void set_bullet(const std::string& item) { bullet = item; }
    void set_head(const std::string& item) { head = item; }
    void set_body(const std::string& item) { body = item; }
    void set_gloves(const std::string& item) { gloves = item; }
    void set_legs(const std::string& item) { legs = item; }

	void add_ability(int ability_id) {
        Ability ab = get_ability_by_id(ability_id);
        if (ab.id == 0) return;

        // Evita duplicati
        for (const auto& existing : abilities) {
            if (existing.id == ab.id) return;
        }
        abilities.push_back(ab);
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
        is_defending = false;
        recalc_combat_stats();
    }

    bool is_alive() const {
        return hp > 0;
    }

    void take_damage(int dmg) {
        hp = std::max(0, hp - dmg);
    }

    void take_nonlethal_damage(int dmg) {
    	hp = std::max(1, hp - dmg);
    }

    void heal(int amount) {
        hp = std::min(max_hp, hp + amount);
    }

    bool use_mp(int amount) {
        if (mp < amount) return false;
        mp -= amount;
        return true;
    }

    void restore_mp(int amount) {
        mp = std::min(max_mp, mp + amount);
    }

    bool gain_exp(int amount) {
    	bool leveled = false;
        exp += amount;
        while (exp >= exp_to_next_level) {
            exp -= exp_to_next_level;
            leveled = true;
            level_up();
        }
        return leveled;
    }

    void level_up() {
        level++;
        exp_to_next_level = static_cast<int>(exp_to_next_level * 1.5f);
        max_hp += 10;
        max_mp += 5;
        hp = max_hp;
        mp = max_mp;
        attack += 2;
        defense += 2;
        magic_attack += 2;
        magic_resistance += 2;
        speed += 1;
        luck += 1;
        reset_combat_stats();
    }
};

inline std::vector<Character> create_random_party() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::string names[4] = {"Kazuya", "Aleph", "Hiroko", "Beth"};
    std::string weapons[4] = {"Survival Knife", "Machete", "Katana", "Stun Rod"};
    std::string guns[4] = {"Beretta 92F", "Glock 17", "MP5", "Shotgun"};
    std::string bullets[4] = {"Normal Bullet", "Poison Bullet", "Nerve Bullet", "Charm Bullet"};
    std::string helmets[4] = {"Visor", "Tactical Helm", "Headband", "Gas Mask"};
    std::string bodies[4] = {"Ella", "Alla", "Olla", "Ulla"};
    std::string gloves[4] = {"Leather Gloves", "Gauntlets", "Cyber Grip", "Knuckles"};
    std::string legs[4] = {"Combat Boots", "Greaves", "Sneakers", "Metal Boots"};

    std::vector<Character> party;

    for (int i = 0; i < 4; i++) {
        Character c(names[i], 1);

        c.set_attack(20 + std::rand() % 8);
        c.set_defense(8 + std::rand() % 8);
        c.set_magic_attack(8 + std::rand() % 8);
        c.set_magic_resistance(8 + std::rand() % 8);
        c.set_speed(8 + std::rand() % 8);
        c.set_luck(8 + std::rand() % 8);
		c.set_status("Normal");
        c.set_weapon(weapons[std::rand() % 4]);
        c.set_gun(guns[std::rand() % 4]);
        c.set_bullet(bullets[std::rand() % 4]);
        c.set_head(helmets[std::rand() % 4]);
        c.set_body(bodies[std::rand() % 4]);
        c.set_gloves(gloves[std::rand() % 4]);
        c.set_legs(legs[std::rand() % 4]);

        c.add_ability(1);  // Dia
        c.add_ability(10); // Lunge
        c.add_ability(20 + (i * 2)); // Agi, Bufu, Zio, Zan
        c.add_ability(50); // Tarukaja
        party.push_back(c);
    }

    return party;
}
