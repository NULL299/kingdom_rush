//File: ArcherTower.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "ArcherTower.h"

// Name - ArcherTower
// Desc - Default constructor. Creates an Archer Tower with default
//        type "archer", damage 1, and location 0
// Preconditions - None
// Postconditions - ArcherTower initialized with default values
ArcherTower::ArcherTower() : Tower("archer", 1, 0){}

// Name - ArcherTower
// Desc - Parameterized constructor. Creates an Archer Tower with
//        the given type, damage, and path location
// Preconditions - The damage >= 1. The location >= 1 and <= PATH_LENGTH.
// Postconditions - ArcherTower initialized with provided values.
ArcherTower::ArcherTower(string type, int damage, int location) : Tower(type, damage, location){}

// Name - ~ArcherTower
// Desc - Destructor for the ArcherTower class
// Preconditions - ArcherTower object exists
// Postconditions - ArcherTower object is deallocated
ArcherTower::~ArcherTower(){}

// Name - Attack
// Desc - Fires one arrow at the first living enemy in the same
//        location. Skips enemies with health <= 0.
//        Returns gold earned (effective hits on the target).
// Preconditions - Enemies vector exists; tower has a valid location
// Postconditions - First matching enemy's health reduced by m_damage;
//                  gold value returned; no other enemies affected
//                  If there are no enemies, it returns 0.
int ArcherTower::Attack(vector<Enemy*> enemies){
    for(unsigned int i = 0; i < enemies.size(); i++) {
        if (enemies.at(i)->GetLocation() == GetLocation()) {
            if (enemies.at(i)->GetHealth() > 0) {
                cout << "The Archer Tower fires an arrow!" << endl;
                return enemies.at(i)->TakeDamage(GetDamage());
            }
        }
    }
    return 0;
}