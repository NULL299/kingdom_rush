//File: Tower.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "Tower.h"

// Name - Tower
// Desc - Default constructor. Creates a Tower with empty type,
//        0 damage, and location 0
// Preconditions - None
// Postconditions - Tower initialized with default values
Tower::Tower(){
    m_damage = 0;
    m_type = "";
    m_location = 0;
}

// Name - Tower
// Desc - Parameterized constructor. Creates a Tower with the given
//        type string, damage value, and path location
// Preconditions -  Must have damage >= 0, location >= 1 and <= PATH_LENGTH
// Postconditions - Tower initialized with provided type, damage, and location
Tower::Tower(string type, int damage, int location){
    m_type = type;
    m_damage = damage;
    m_location = location;
}

// Name - ~Tower
// Desc - Virtual destructor to ensure correct cleanup in derived classes
// Preconditions - Tower object exists
// Postconditions - Tower object is deallocated
Tower::~Tower(){}

// Name - GetDamage
// Desc - Returns the tower's current damage value
// Preconditions - Tower object exists
// Postconditions - No changes; returns m_damage
int Tower::GetDamage(){return m_damage;}

// Name - GetType
// Desc - Returns the tower's type string (e.g. "archer", "mage", "artillery")
// Preconditions - Tower object exists
// Postconditions - No changes; returns m_type
string Tower::GetType(){return m_type;}

// Name - GetLocation
// Desc - Returns the tower's current position on the path
// Preconditions - Tower object exists. Must be <= PATH_LENGTH
// Postconditions - No changes; returns m_location
int Tower::GetLocation(){return m_location;}

// Name - SetDamage
// Desc - Sets the tower's damage to the provided value
// Preconditions - Tower object exists
// Postconditions - m_damage updated to the given value
void Tower::SetDamage(int damage){
    m_damage = damage;
}

// Name - SetType
// Desc - Sets the tower's type string to the provided value
// Preconditions - Tower object exists
// Postconditions - m_type updated to the given string
void Tower::SetType(string type){
    m_type = type;
}

// Name - SetLocation
// Desc - Sets the tower's position on the path to the provided value
// Preconditions - Tower object exists
// Postconditions - m_location updated to the given value
void Tower::SetLocation(int location){
    m_location = location;
}

// Name - Attack
// Desc - Pure virtual. Attacks enemies in the tower's location.
//        Returns total gold earned from effective hits.
// Preconditions - Enemies vector is populated; tower has valid location
// Postconditions - Affected enemies have reduced health; gold value returned
int Tower::Attack(vector<Enemy*> enemies){
    int gold = 0;
    for(unsigned int i = 0; i < enemies.size(); i++){
        if(enemies.at(i)->GetLocation() == m_location){
            gold += enemies.at(i)->TakeDamage(m_damage);
        }
    }
    return gold;
}

// Name - operator<<
// Desc - Overloaded output operator. Prints the tower's type, location,
//        and damage in the format:
//        "<Type> Tower: Location <loc> Damage: <dmg>"
// Preconditions - Tower object exists
// Postconditions - No changes to Tower; output written to stream
ostream& operator<<(ostream &out, Tower &tower){
    out << tower.m_type << " Tower: " << "Location " << tower.m_location << " Damage: " << tower.m_damage;
    return out;
}
