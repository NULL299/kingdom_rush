//File: MageTower.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "MageTower.h"

// Name - MageTower
// Desc - Default constructor. Creates a Mage Tower with default
//        type "mage", damage 1, and location 0
// Preconditions - None
// Postconditions - MageTower initialized with default values
MageTower::MageTower() : Tower("mage", 1, 0){}

// Name - MageTower
// Desc - Parameterized constructor. Creates a Mage Tower with
//        the given type, damage, and path location
// Preconditions - The damage >= 1. The location >= 1 and <= PATH_LENGTH.
// Postconditions - MageTower initialized with provided values
MageTower::MageTower(string type, int damage, int location) : Tower(type, damage, location){}

// Name - ~MageTower
// Desc - Destructor for the MageTower class
// Preconditions - MageTower object exists
// Postconditions - MageTower object is deallocated
MageTower::~MageTower(){}

// Name - Attack
// Desc - Hits every living enemy at this location twice:
//        once for the arcane bolt and once for the arcane echo.
//        Only targets enemies with health > 0.
//        Returns total gold earned (sum of hits across both passes).
// Preconditions - enemies vector exists; tower has a valid location
// Postconditions - All matching enemies' health reduced by m_damage twice;
//                  total gold value returned. If no enemies, return 0.
int MageTower::Attack(vector<Enemy*> enemies){
    bool print = false;
    int gold = 0;

    for(unsigned int i = 0; i < enemies.size(); i++) {
        if (enemies.at(i)->GetLocation() == GetLocation()) {
            if (enemies.at(i)->GetHealth() > 0) {
                if (!print) cout << "The Mage Tower launches an arcane bolt!" << endl;
                print = true;
                gold += enemies.at(i)->TakeDamage(GetDamage());
            }
        }
    }

    if (print) cout << "The arcane energy echoes back!" << endl;
    for(unsigned int i = 0; i < enemies.size(); i++) {
        if (enemies.at(i)->GetLocation() == GetLocation()) {
            if (enemies.at(i)->GetHealth() > 0) {
                gold += enemies.at(i)->TakeDamage(GetDamage());
            }
        }
    }

    return gold;
}