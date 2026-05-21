//File: Game.cpp
//Project: CMSC202 Project 4, spring 2026
//Author: Peyton Bowden
//Date: 4/14/26
//Email: peytonb1@umbc.edu
//Description:

#include "Game.h"

// Name - Game
// Desc - Default constructor. Initializes the game state with starting
//        gold, lives, and round number. Vectors begin empty.
// Preconditions - None
// Postconditions - Game ready to begin; m_curRound, m_curGold, and
//                  m_curLife set to their starting constants
Game::Game(){
    m_curGold = START_GOLD;
    m_curLife = START_LIFE;
    m_curRound = START_ROUND;
}

// Name - ~Game
// Desc - Destructor. Deallocates all dynamically allocated Tower and
//        Enemy objects stored in m_towers and m_enemies.
// Preconditions - Game object exists
// Postconditions - All heap memory freed; no memory leaks
Game::~Game(){
    for(unsigned int i = 0; i < m_enemies.size(); i++){
        delete m_enemies.at(i);
    }
    for(unsigned int i = 0; i < m_towers.size(); i++){
        delete m_towers.at(i);
    }
}

// Name - StartGame
// Desc - Entry point for the game loop. Prints the welcome banner and
//        repeatedly calls MainMenu until the player chooses to quit.
// Preconditions - Game object constructed
// Postconditions - Game has run to completion; player has exited
void Game::StartGame(){
    int selection;
    cout << "Welcome to UMBC Kingdom Rush!" << endl;
    cout << "Defend the realm against the Orc horde!\n" << endl;

    do{
        selection = MainMenu();
        cout << '\n';
		if(m_curLife < 1){
			cout << "The kingdom has fallen. Game over." << endl;
			cout << "The kingdom thanks you for your service!" << endl;
		}
    }while(selection != 6 && m_curLife > 1);
}

// Name - MainMenu
// Desc - Displays the main menu and prompts the player for a choice.
//        Validates input and dispatches to the appropriate function.
//        Returns the player's validated menu selection.
// Preconditions - Game is in a valid state
// Postconditions - One menu action executed; game state may be updated
int Game::MainMenu(){
    int choice = 0;
    cout << "What would you like to do?\n"
            "1. View Map\n"
            "2. Build New Tower\n"
            "3. Upgrade Existing Tower\n"
            "4. Progress Round\n"
            "5. Check Kingdom Status\n"
            "6. Quit" << endl;

    cin >> choice;
    if(cin.peek() == '\n'){
        cin.clear();
        cin.ignore(256, '\n');
    }
    switch(choice){
        case 1:
            PrintMap();
            return choice;
        case 2:
            BuyTower();
            return choice;
        case 3:
            if(m_curGold < COST_UPGRADE){
                cout << "Not enough gold!" << endl;
            }else if(m_towers.size() <= 0){
                cout << "No Towers to upgrade!" << endl;
            }else{
                UpgradeTower();
            }
            return choice;
        case 4:
            PlayRound();
            return choice;
        case 5:
            Stats();
            return choice;
        case 6:
            return choice;
        default:
            return 0;
    }
}

// Name - PrintMap
// Desc - Prints each location on the path showing the towers stationed
//        there and the enemies currently at that position.
//        Displays "None" when a location has no towers or enemies.
// Preconditions - Game object exists; m_towers and m_enemies may be empty
// Postconditions - No changes to game state; map printed to cout
void Game::PrintMap(){
    int towerCount = 0;
    int enemyCount = 0;
    //Loops through for all locations
    for(int j = 1; j < 4; j++) {
        cout << "\n** Location " << j << " **\n-- Towers --" << endl;

        for (unsigned int i = 0; i < m_towers.size(); i++) {
            if (m_towers.at(i)->GetLocation() == j) {
                cout << *m_towers.at(i) << endl;
                towerCount++;
            }
        }
        if (towerCount == 0) cout << "None" << endl;

        cout << "<< Enemies >>" << endl;
        for (unsigned int i = 0; i < m_enemies.size(); i++) {
            if (m_enemies.at(i)->GetLocation() == j) {
                cout << *m_enemies.at(i) << endl;
                enemyCount++;
            }
        }
        if (enemyCount == 0) cout << "None" << endl;
        towerCount = 0;
        enemyCount = 0;
    }
}

// Name - Stats
// Desc - Prints the current game statistics: round number, number of
//        towers deployed, current gold, and current lives remaining.
// Preconditions - Game object exists
// Postconditions - No changes to game state; stats printed to cout
void Game::Stats(){
    int statWid = 20;
    cout << left << setw(statWid) << "\n** KINGDOM STATUS **" << endl;
    cout << left << setw(statWid) << "Current Round: " << right << m_curRound << endl;
    cout << left << setw(statWid) <<  "Towers Deployed: " << right << m_towers.size() << endl;
    cout << left << setw(statWid) << "Current Gold: " << right << m_curGold << endl;
    cout << left << setw(statWid) << "Kingdom Health: " << right << m_curLife << endl;
}

// Name - BuyTower
// Desc - Displays the tower purchase menu and prompts the player to
//        choose a tower type or cancel. Validates the player has enough
//        gold before purchasing. Calls PlaceTower on success.
// Preconditions - Game is in a valid state
// Postconditions - New tower added to m_towers and gold deducted, or
//                  no change if player cancels or has insufficient gold
void Game::BuyTower(){
    int choice;
    int towersWid = 17;
    do {
        cout << "\nWhich tower would you like to build?" << endl;
        cout << left << setw(towersWid) << "1. Archer Tower " << right << "(Cost: " << COST_ARCHER << " gold)" << endl;
        cout << left << setw(towersWid) << "2. Mage Tower " << right << "(Cost: " << COST_MAGE << " gold)" << endl;
        cout << left << setw(towersWid) << "3. Artillery " << right << "(Cost: " << COST_ARTILLERY << " gold)" << endl;
        cout << "4. Cancel" << endl;

        cin >> choice;
        if (cin.peek() == '\n') {
            cin.clear();
            cin.ignore(256, '\n');
        }
    }while(choice < 1 || choice > 4);

    switch(choice){
        case 1:
            if(COST_ARCHER > m_curGold){
                cout << "Not enough gold!" << endl;
                break;
            }else{
                PlaceTower(choice);
                m_curGold -= COST_ARCHER;
            }
            break;
        case 2:
            if(COST_MAGE > m_curGold){
                cout << "Not enough gold!" << endl;
                break;
            }else{
                PlaceTower(choice);
                m_curGold -= COST_MAGE;
            }
            break;
        case 3:
            if(COST_ARTILLERY > m_curGold){
                cout << "Not enough gold!" << endl;
                break;
            }else{
                PlaceTower(choice);
                m_curGold -= COST_ARTILLERY;
            }
            break;
        default:
            break;
    }
}

// Name - PlaceTower
// Desc - Prompts the player to choose a path location (1 to PATH_LENGTH)
//        and dynamically allocates the tower type indicated by choice,
//        placing it at the selected location.
// Preconditions - Choice is a valid type (1=Archer, 2=Mage, 3=Artillery)
// Postconditions - New tower added to m_towers at the chosen location
void Game::PlaceTower(int choice){
    int place;
    do{
        cout << "Where would you like to place the tower? (1-3)" << endl;
        cin >> place;
        if (cin.peek() == '\n') {
            cin.clear();
            cin.ignore(256, '\n');
        }
    }while(place < 1 || place > 3);

    if(choice == 1) {
        ArcherTower *Tower = new ArcherTower("Archer", DAMAGE_ARCHER, place);
        cout << "Archer Tower built at location " << place << '!' << endl;
        m_towers.push_back(Tower);
    }

    if(choice == 2) {
        MageTower *Tower = new MageTower("Mage", DAMAGE_MAGE, place);
        cout << "Mage Tower built at location " << place << '!' << endl;
        m_towers.push_back(Tower);
    }

    if(choice == 3) {
        Artillery *Tower = new Artillery("Artillery", DAMAGE_ARCHER, place);
        cout << "Artillery Tower built at location " << place << '!' << endl;
        m_towers.push_back(Tower);
    }
}

// Name - UpgradeTower
// Desc - Lists all deployed towers and prompts the player to select one
//        to upgrade. Deducts COST_UPGRADE gold and increases the tower's
//        damage by UPGRADE_VALUE. Validates player has enough gold.
// Preconditions - At least one tower in m_towers; player has enough gold
// Postconditions - Selected tower's damage increased; gold deducted
void Game::UpgradeTower(){
    unsigned int choice;

    do {
        cout << "Which tower would you like to upgrade? (1-" << m_towers.size() << ')' << endl;
        for(unsigned int i = 0; i < m_towers.size(); i++){
            cout << i + 1 << ". " << *m_towers.at(i) << endl;
        }

        cin >> choice;
        if (cin.peek() == '\n') {
            cin.clear();
            cin.ignore(256, '\n');
        }
    }while(choice < 1 || choice > m_towers.size());
    choice--;

    int newAttack = m_towers.at(choice)->GetDamage() + UPGRADE_VALUE;
    m_towers.at(choice)->SetDamage(newAttack);
    m_curGold -= COST_UPGRADE;
    cout << m_towers.at(choice)->GetType() << " Tower at location " << m_towers.at(choice)->GetLocation() << " upgraded!" <<endl;
}

// Name - PlayRound
// Desc - Runs one full round of the game: spawns enemies, resolves combat
//        between towers and enemies, removes defeated enemies, moves
//        remaining enemies forward, then checks if any reached the exit.
//        Increments m_curRound on completion.
// Preconditions - Game is in a valid state with life > 0
// Postconditions - m_curRound incremented; enemies moved or removed;
//                  m_curLife reduced for any enemies that reached the exit
void Game::PlayRound(){
    cout << "\n=== Wave " << m_curRound << " begins! ===" << endl;
    SpawnEnemies();
    ResolveCombat();
    RemoveDefeated();
    MoveEnemies();
    CheckPath();
    cout << "=== Wave " << m_curRound << " complete! ===" << endl;
    m_curRound++;
}

// Name - SpawnEnemies
// Desc - Spawns m_curRound enemies at START_ENEMY, each with health
//        equal to their spawn index (1 through m_curRound).
//        Prints the name of each enemy as it appears.
// Preconditions - Called at the start of PlayRound
// Postconditions - m_curRound new Orc enemies added to m_enemies
void Game::SpawnEnemies(){
    for(int i = 0; i < m_curRound; i++){
        Orc *orcSpawn = new Orc((i + 1), (START_ENEMY + 1));
        m_enemies.push_back(orcSpawn);
        cout << "A " << orcSpawn->GetTier() << " marches toward the kingdom!" << endl;
    }
}

// Name - ResolveCombat
// Desc - Iterates over all towers and calls Attack() on each, passing
//        the full m_enemies vector. Accumulates gold earned from hits
//        and adds it to m_curGold.
// Preconditions - m_towers and m_enemies may be empty
// Postconditions - Enemies' health reduced per tower attacks;
//                  m_curGold increased by total gold earned
void Game::ResolveCombat() {
    for (unsigned int i = 0; i < m_towers.size(); i++) {
        m_curGold += m_towers.at(i)->Attack(m_enemies);
    }
}

// Name - RemoveDefeated
// Desc - Scans m_enemies and removes any enemy with health <= 0.
//        Deallocates the enemy object and erases it from the vector.
//        Runs up to 5 times to ensure all defeated enemies are cleared.
// Preconditions - m_enemies may contain enemies with health <= 0
// Postconditions - All enemies with health <= 0 removed and deallocated
void Game::RemoveDefeated() {
    int remove;
    bool noHealth = false;

    do {
        noHealth = false;
        for (unsigned int i = 0; i < m_enemies.size(); i++) {
            if (m_enemies.at(i)->GetHealth() <= 0) {
                noHealth = true;
                remove = i;
            }
        }
        if(noHealth) {
            delete m_enemies.at(remove);
            m_enemies.at(remove) = nullptr;
            m_enemies.erase(m_enemies.begin() + remove);
        }
    }while(noHealth);
}

// Name - MoveEnemies
// Desc - Increments the location of every enemy in m_enemies by 1,
//        advancing them one step closer to the exit. Prints a message
//        indicating the enemies are moving.
// Preconditions - m_enemies may be empty
// Postconditions - All enemies' m_location increased by 1
void Game::MoveEnemies(){
    cout << "The enemy horde advances!" << endl;
    for(unsigned int i = 0; i < m_enemies.size(); i++){
        int newLocation = m_enemies.at(i)->GetLocation() + 1;
        m_enemies.at(i)->SetLocation(newLocation);
    }
}

// Name - CheckPath
// Desc - Scans m_enemies for any enemy that has reached or passed
//        PATH_LENGTH (the exit). For each such enemy, reduces m_curLife
//        by the orc's health, prints a warning,
//        and removes it from the vector.
//        Runs up to 5 times to ensure all escapees are processed.
//        Ends the game if m_curLife drops to 0 or below.
// Preconditions - m_enemies may be empty; m_curLife >= 0
// Postconditions - Escaped enemies removed; m_curLife reduced accordingly
void Game::CheckPath(){
    bool atEnd = false;
    int itRemove;

    do {
        atEnd = false;
        for (unsigned int i = 0; i < m_enemies.size(); i++) {
            if (m_enemies.at(i)->GetLocation() > PATH_LENGTH) {
                atEnd = true;
				itRemove = i;
            }
        }
        if(atEnd) {
            cout << "A " << m_enemies.at(itRemove)->GetTier() << " breached the gates! Kingdom takes "
            << m_enemies.at(itRemove)->GetHealth() << " damage!" << endl;
            m_curLife -= m_enemies.at(itRemove)->GetHealth();
            delete m_enemies.at(itRemove);
            m_enemies.at(itRemove) = nullptr;
            m_enemies.erase(m_enemies.begin() + itRemove);
        }
    }while(atEnd);
}