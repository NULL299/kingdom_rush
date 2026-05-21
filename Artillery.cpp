//File: Artillery.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "Artillery.h"

// Name - Artillery
// Desc - Default constructor. Creates an Artillery Tower with default
//        type "artillery", damage 1, and location 0
// Preconditions - None
// Postconditions - Artillery initialized with default values
Artillery::Artillery() : Tower("artillery", 1, 0){}

// Name - Artillery
// Desc - Parameterized constructor. Creates an Artillery Tower with
//        the given type, damage, and path location
// Preconditions - The damage >= 1. The location >= 1 and <= PATH_LENGTH.
// Postconditions - Artillery initialized with provided values
Artillery::Artillery(string type, int damage, int location) : Tower(type, damage, location){}

// Name - ~Artillery
// Desc - Destructor for the Artillery class
// Preconditions - Artillery object exists
// Postconditions - Artillery object is deallocated
Artillery::~Artillery(){}

// Name - Attack
// Desc - Launches a boulder to damages ALL living enemies at this location.
//        Only targets enemies with health > 0.
//        Returns total gold earned (sum of hits across all targets).
// Preconditions - Enemies vector exists; tower has a valid location
// Postconditions - All matching enemies' health reduced by m_damage;
//                  total gold value returned. If no enemies, returns 0.
int Artillery::Attack(vector<Enemy*> enemies){
    bool print = false;
    int gold = 0;
    for(unsigned int i = 0; i < enemies.size(); i++) {
        if (enemies.at(i)->GetLocation() == GetLocation()) {
            if (enemies.at(i)->GetHealth() > 0) {
                if (!print) cout << "The Artillery Tower launches a boulder! BOOM!" << endl;
                print = true;
                gold += enemies.at(i)->TakeDamage(GetDamage());
            }
        }
    }
    return gold;
}