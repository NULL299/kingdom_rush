//File: Enemy.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "Enemy.h"

// Name - Enemy
// Desc - Default constructor. Creates an Enemy with health 0 at location 0.
// Preconditions - None
// Postconditions - Enemy object initialized with default values
Enemy::Enemy(){ //may want to change
    m_health = 0;
    m_location = 0;
}

// Name - Enemy
// Desc - Parameterized constructor. Creates an Enemy with the given health
//        and starting location on the path.
// Preconditions - Requires health >= 0, location >= 0 and <= PATH_LENGTH
// Postconditions - Enemy initialized with provided health and location
Enemy::Enemy(int health, int location){
    m_health = health;
    m_location = location;
}

// Name - ~Enemy
// Desc - Virtual destructor to ensure correct cleanup in derived classes
// Preconditions - Enemy object exists
// Postconditions - Enemy object is deallocated
Enemy::~Enemy(){}

// Name - GetHealth
// Desc - Returns the enemy's current health value
// Preconditions - Enemy object exists
// Postconditions - No changes; returns m_health
int Enemy::GetHealth(){return m_health;}

// Name - SetHealth
// Desc - Sets the enemy's health to the provided value
// Preconditions - Enemy object exists
// Postconditions - m_health updated to the given value
void Enemy::SetHealth(int health){
    m_health = health;
}

// Name - GetLocation
// Desc - Returns the enemy's current position on the path
// Preconditions - Enemy object exists
// Postconditions - No changes; returns m_location
int Enemy::GetLocation(){return m_location;}

// Name - SetLocation
// Desc - Sets the enemy's position on the path to the provided value
// Preconditions - Enemy object exists
// Postconditions - m_location updated to the given value
void Enemy::SetLocation(int location){
    m_location = location;
}

// Name - TakeDamage
// Desc - Pure virtual. Applies damage to the enemy and returns
//        the number of effective hits (used to calculate gold earned).
// Preconditions - Requires damage > 0; enemy health >= 0
// Postconditions - Enemy health reduced; tier updated in derived class
int Enemy::TakeDamage(int damage){
    if(m_health <= 0){
        return 0;
    }
    m_health -= damage;
    return 1;
}