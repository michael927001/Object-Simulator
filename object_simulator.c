/*
 * Object Simulator Assignment
 * Computer Science XII - Computer Systems
 * 
 * This program simulates object-oriented programming using structs and
 * function pointers to understand how Python's class system works at the
 * implementation level.
 * 
 * You'll build an RPG character system with inheritance and polymorphism.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// =============================================================================
// PART 1: BASE CHARACTER STRUCT
// =============================================================================
// Define the base Character "class" that other character types will inherit from.
// This struct contains data fields and function pointers (simulating methods).

typedef struct Character {
    char name[50];
    int health;
    int level;
    void (*attack)(struct Character* self);
    void (*take_damage)(struct Character* self, int damage);
} Character;

// =============================================================================
// PART 2: CHARACTER METHODS
// =============================================================================
// Implement the actual functions that Character structs will point to.
// These simulate "methods" in Python classes.

void character_attack(Character* self) {
    printf("%s performs a basic attack!\n", self->name);
}

void character_take_damage(Character* self, int damage) {
    self->health -= damage;
    if (self->health < 0) {
        self->health = 0;
    }
    printf("%s takes %d damage! Health: %d\n", self->name, damage, self->health);
}

void character_init(Character* self, const char* name, int health, int level) {
    strncpy(self->name, name, sizeof(self->name) - 1);
    self->name[sizeof(self->name) - 1] = '\0';
    self->health = health;
    self->level = level;
    self->attack = character_attack;
    self->take_damage = character_take_damage;
}

// =============================================================================
// PART 3: DERIVED CHARACTER TYPES
// =============================================================================
// Create specialized Warrior and Mage types that "inherit" from Character
// using composition (embedding the base struct as the first member).

typedef struct Warrior {
    Character base;
    int strength;
} Warrior;

typedef struct Mage {
    Character base;
    int mana;
} Mage;

// =============================================================================
// PART 4: POLYMORPHIC METHODS
// =============================================================================
// Implement specialized attack methods that override the base Character attack.
// This demonstrates polymorphism - same function call, different behavior.

void warrior_attack(Character* self) {
    Warrior* w = (Warrior*)self;
    printf("%s swings sword with %d strength!\n", w->base.name, w->strength);
}

void mage_attack(Character* self) {
    Mage* m = (Mage*)self;

    if (m->mana >= 10) {
        m->mana -= 10;
        printf("%s casts fireball using %d mana!\n", m->base.name, m->mana);
    } else {
        printf("%s is out of mana!\n", m->base.name);
    }
}

void warrior_init(Warrior* w, const char* name, int health, int level, int strength) {
    character_init(&w->base, name, health, level);
    w->strength = strength;
    w->base.attack = warrior_attack;
}

void mage_init(Mage* m, const char* name, int health, int level, int mana) {
    character_init(&m->base, name, health, level);
    m->mana = mana;
    m->base.attack = mage_attack;
}

// =============================================================================
// MAIN FUNCTION
// =============================================================================

int main() {
    printf("=============================================================\n");
    printf("         OBJECT SIMULATOR: RPG Character System\n");
    printf("=============================================================\n");

    Character hero;
    character_init(&hero, "Adventurer", 100, 1);
    hero.attack(&hero);
    hero.take_damage(&hero, 15);

    printf("\n");

    Warrior warrior;
    warrior_init(&warrior, "Thorin", 150, 5, 25);
    warrior.base.attack(&warrior.base);
    warrior.base.take_damage(&warrior.base, 20);

    printf("\n");

    Mage mage;
    mage_init(&mage, "Gandalf", 80, 7, 25);
    mage.base.attack(&mage.base);
    mage.base.attack(&mage.base);
    mage.base.attack(&mage.base);
    mage.base.take_damage(&mage.base, 12);

    printf("\nPolymorphism Demo:\n");

    Character* party[3];
    party[0] = &hero;
    party[1] = (Character*)&warrior;
    party[2] = (Character*)&mage;

    for (int i = 0; i < 3; i++) {
        party[i]->attack(party[i]);
    }

    printf("\n=============================================================\n");
    printf("Object simulation complete!\n");
    printf("=============================================================\n");

    return 0;
}