//File: Orc.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "Orc.h"

// Name - Orc
// Desc - Default constructor. Creates an Orc (HP 1) at location 0
// Preconditions - None
// Postconditions - Orc initialized as an "Orc"  with health 1 at location 0
Orc::Orc() : Enemy(0, 1){
    m_tier = "Orc";
}

// Name - Orc
// Desc - Parameterized constructor. Creates an Orc enemy at the given
//        armor tier (health) and path location
// Preconditions - health >= 1, location >= 0
// Postconditions - Orc initialized with given health; tier set accordingly
Orc::Orc(int health, int location) : Enemy(health, location){
    UpdateTier();
}

// Name - ~Orc
// Desc - Destructor for the Orc class
// Preconditions - Orc object exists
// Postconditions - Orc object is deallocated
Orc::~Orc(){}

// Name - TakeDamage
// Desc - Reduces health by the damage amount and prints the result.
//        Returns the number of effective hits landed
//        (lesser of current health and incoming damage).
//        Updates the displayed tier after damage is applied.
//        If health drops to 0 or below, the enemy is destroyed.
// Preconditions - Requires damage > 0 and Orc health >= 0
// Postconditions - m_health reduced; m_tier updated to match new health
int Orc::TakeDamage(int damage){
    string oldTier = GetTier();
    int hitTaken = (damage < GetHealth()) ? damage : GetHealth();
    cout << "The " << GetTier() << " takes " << hitTaken << " damage!" << endl;
    SetHealth(GetHealth() - damage);
    UpdateTier();
    string newTier = GetTier();

    if (GetHealth() <= 0) {
        cout << "The " << oldTier << " has been defeated!" << endl;
    }else if (oldTier != newTier) {
        cout << "The " << oldTier << " is stripped down to a " << newTier << '!' << endl;
    }
    return hitTaken;
}

// Name - GetTier
// Desc - Returns the current tier name based on remaining health:
//        1=Orc, 2=Strong Orc, 3=Orc Warrior, 4=Orc Captain,
//        5=Orc Knight, 6+=Orc Lord
// Preconditions - Orc object exists
// Postconditions - No changes; returns m_tier string
string Orc::GetTier(){return m_tier;}

// Name - UpdateTier
// Desc - Helper function. Keeps m_tier in sync with current health value.
//        Called internally after any health change.
// Preconditions - m_health has been updated
// Postconditions - m_tier set to the name matching the current health value
void Orc::UpdateTier(){
    int health = GetHealth();
    switch(health){
        case 0:
        case 1:
            m_tier = "Orc";
            break;
        case 2:
            m_tier = "Strong Orc";
            break;
        case 3:
            m_tier = "Orc Warrior";
            break;
        case 4:
            m_tier = "Orc Captain";
            break;
        case 5:
            m_tier = "Orc Knight";
            break;
        default:
            m_tier = "Orc Lord";
    }
}

// Name - operator<<
// Desc - Overloaded output operator. Prints the enemy's tier and health
//        in the format: "Enemy: <tier> Health: <health>"
// Preconditions - Enemy object exists
// Postconditions - No changes to Enemy; output stream returned
ostream& operator<<(ostream &out, Enemy &enemy){
    out << "Enemy: " << enemy.GetTier() << " Health: " << enemy.m_health;
    return out;
}