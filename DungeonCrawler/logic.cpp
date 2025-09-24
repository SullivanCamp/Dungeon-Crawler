#include <iostream>
#include <fstream>
#include <string>
#include "logic.h"

using std::cout, std::endl, std::ifstream, std::string;

/**
 * TODO: Student implement this function
 * Load representation of the dungeon level from file into the 2D map.
 * Calls createMap to allocate the 2D array.
 * @param   fileName    File name of dungeon level.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object by reference to set starting position.
 * @return  pointer to 2D dynamic array representation of dungeon map with player's location., or nullptr if loading fails for any reason
 * @updates  maxRow, maxCol, player
 */
char** loadLevel(const string& fileName, int& maxRow, int& maxCol, Player& player) {
    ifstream level(fileName);
    
    if (!(level.is_open())) {
        cout << "Error: Could not open file " << fileName << endl;
        return nullptr;
    }

    if (!(level >> maxRow >> maxCol >> player.row >> player.col)) {
        cout << "Error" << endl;
        return nullptr;
    }

    if (maxRow > INT32_MAX / maxCol && maxCol != 0) {
        cout << "Error: Map size exceeds allowed limits." << endl;
        return nullptr;
    }
    if(maxCol <= 0 || maxRow <= 0)
    {
        cout << "Error";
        return nullptr;
    }

    if (player.row < 0 || player.row >= maxRow || player.col < 0 || player.col >= maxCol) {
        cout << "Error: Player starting position is out of bounds." << endl;
        return nullptr;
    }

    char** map = createMap(maxRow, maxCol);
    
    if (map == nullptr) {
        cout << "Error: Could not create map." << endl;
        return nullptr;
    }

    int charCount = 0;
    for (int i = 0; i < maxRow; i++) {
        for (int j = 0; j < maxCol; j++) {
            if (!(level >> map[i][j])) {
                cout << "Error: File format is incorrect or insufficient data in file." << endl;
                return nullptr;
            }
            charCount++;
        }
    }
    bool exitCheck = false;
    for(int i = 0; i < maxRow; i ++)
    {
        for(int j = 0; j < maxCol; j++)
        {
            if(map[i][j] == TILE_DOOR || map[i][j] == TILE_EXIT)
                exitCheck = true;
            
        }
    }
    if(exitCheck == false)
    {
        cout << "Error" << endl;
        return nullptr;
    }
    char extraChar;
    if (level >> extraChar) {
        cout << "Error: File contains extra data beyond expected map size." << endl;
        return nullptr;
    }
    if(map[player.row][player.col] != TILE_OPEN)
    {
        cout << "Error.";
        return nullptr;
    }
    map[player.row][player.col] = TILE_PLAYER;
    return map;
}

/**
 * TODO: Student implement this function
 * Translate the character direction input by the user into row or column change.
 * That is, updates the nextRow or nextCol according to the player's movement direction.
 * @param   input       Character input by the user which translates to a direction.
 * @param   nextRow     Player's next row on the dungeon map (up/down).
 * @param   nextCol     Player's next column on dungeon map (left/right).
 * @updates  nextRow, nextCol
 */
void getDirection(char input, int& nextRow, int& nextCol) {
    input = tolower(input);
    if(input == 'w')
    {
        nextRow--;
    }
    if(input =='a')
    {
        nextCol--;
    }
    if(input == 's')
    {
        nextRow++;
    }
    if(input == 'd')
    {
        nextCol++;
    }
    if(input == 'e')
    {
        nextRow = 0;
        nextCol = 0;
    }
}

/**
 * TODO: [suggested] Student implement this function
 * Allocate the 2D map array.
 * Initialize each cell to TILE_OPEN.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @return  2D map array for the dungeon level, holds char type.
 */
char** createMap(int maxRow, int maxCol) {
    char** map = new char*[maxRow];
    for(int i = 0; i < maxRow; i ++)
    {
        map[i] = new char[maxCol];
    }
    for(int i = 0; i < maxRow; i++)
    {
        for(int j = 0; j < maxCol; j++)
        {
            map[i][j] = TILE_OPEN;
        }
    }
    return map;
}

/**
 * TODO: Student implement this function
 * Deallocates the 2D map array.
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @return None
 * @update map, maxRow
 */
void deleteMap(char**& map, int& maxRow) {
    if(map == nullptr)
        return;
    for(int i = 0; i < maxRow; i++)
    {
        delete [] map[i];
    }
    delete[] map;
    maxRow = 0;
    map = nullptr;
}

/**
 * TODO: Student implement this function
 * Resize the 2D map by doubling both dimensions.
 * Copy the current map contents to the right, diagonal down, and below.
 * Do not duplicate the player, and remember to avoid memory leaks!
 * You can use the STATUS constants defined in logic.h to help!
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height), to be doubled.
 * @param   maxCol      Number of columns in the dungeon table (aka width), to be doubled.
 * @return  pointer to a dynamically-allocated 2D array (map) that has twice as many columns and rows in size.
 * @update maxRow, maxCol
 */
char** resizeMap(char** map, int& maxRow, int& maxCol) {
    int newRow = maxRow*2;
    int newCol = maxCol*2;

    if(map == nullptr || maxRow <= 0 || maxCol <= 0)
        return nullptr;
    
    char** newArray= new char*[newRow];

    for(int i = 0; i < newRow; i++)
    {
        newArray[i] = new char[newCol];
    }
    for(int i = 0; i < maxRow; i++)
    {
        for(int j = 0; j < maxCol; j++)
        {          
            newArray[i][j] = map[i][j];
            if(map[i][j] != TILE_PLAYER)
            {
                newArray[i+maxRow][j] = map[i][j];
                newArray[i][j+maxCol] = map[i][j];
                newArray[i+maxRow][j+maxCol] = map[i][j];
            }
            else
            {
                newArray[i+maxRow][j] = TILE_OPEN;
                newArray[i][j+maxCol] = TILE_OPEN;
                newArray[i+maxRow][j+maxCol] = TILE_OPEN;
            }
        }
    }
    deleteMap(map, maxRow);
    maxRow = newRow;
    maxCol = newCol;
    return newArray;
}

/**
 * TODO: Student implement this function
 * Checks if the player can move in the specified direction and performs the move if so.
 * Cannot move out of bounds or onto TILE_PILLAR or TILE_MONSTER.
 * Cannot move onto TILE_EXIT without at least one treasure. 
 * If TILE_TREASURE, increment treasure by 1.
 * Remember to update the map tile that the player moves onto and return the appropriate status.
 * You can use the STATUS constants defined in logic.h to help!
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object to by reference to see current location.
 * @param   nextRow     Player's next row on the dungeon map (up/down).
 * @param   nextCol     Player's next column on dungeon map (left/right).
 * @return  Player's movement status after updating player's position.
 * @update map contents, player
 */
int doPlayerMove(char** map, int maxRow, int maxCol, Player& player, int nextRow, int nextCol) {

     if (nextRow < 0 || nextRow >= maxRow || nextCol < 0 || nextCol >= maxCol || 
        map[nextRow][nextCol] == TILE_PILLAR || map[nextRow][nextCol] == TILE_MONSTER) {
        nextRow = player.row;
        nextCol = player.col;
        return STATUS_STAY;
    }
    if(map[nextRow][nextCol] == TILE_EXIT && player.treasure == 0)
    {
        nextRow = player.row;
        nextCol = player.col;
        return STATUS_STAY;  
    }
    map[player.row][player.col] = TILE_OPEN;
    player.row = nextRow;
    player.col = nextCol;
    if(map[player.row][player.col] == TILE_AMULET)
    {
        map[player.row][player.col] = TILE_PLAYER;
        return STATUS_AMULET;
    }
    if(map[player.row][player.col] == TILE_DOOR)
    {
        map[player.row][player.col] = TILE_PLAYER;
        return STATUS_LEAVE;
    }    
    if(nextRow == 0 && nextCol == 0)
        return STATUS_STAY;
    if(map[player.row][player.col] == TILE_TREASURE)
    {
        player.treasure++;
        map[player.row][player.col] = TILE_PLAYER;
        return STATUS_TREASURE;
    }
    if(player.treasure > 0 && map[player.row][player.col] == TILE_EXIT)
    {
        map[player.row][player.col] = TILE_PLAYER;
        return STATUS_ESCAPE;
    }
    map[player.row][player.col] = TILE_PLAYER;
    
    nextRow = 0;
    nextCol = 0;
    return STATUS_MOVE;
}

/**
 * TODO: Student implement this function
 * Update monster locations:
 * We check up, down, left, right from the current player position.
 * If we see an obstacle, there is no line of sight in that direction, and the monster does not move.
 * If we see a monster before an obstacle, the monster moves one tile toward the player.
 * We should update the map as the monster moves.
 * At the end, we check if a monster has moved onto the player's tile.
 * @param   map         Dungeon map.
 * @param   maxRow      Number of rows in the dungeon table (aka height).
 * @param   maxCol      Number of columns in the dungeon table (aka width).
 * @param   player      Player object by reference for current location.
 * @return  Boolean value indicating player status: true if monster reaches the player, false if not.
 * @update map contents
 */
bool doMonsterAttack(char** map, int maxRow, int maxCol, const Player& player) {
    for (int i = player.row - 1; i >= 0; i--) {
        if (map[i][player.col] == TILE_PILLAR) 
            break;  
        if (map[i][player.col] == TILE_MONSTER) {
            map[i][player.col] = TILE_OPEN; 
            if (i + 1 == player.row) 
            {
                map[i + 1][player.col] = TILE_MONSTER;  
            }
            map[i + 1][player.col] = TILE_MONSTER;  
        }
    }
    
    for (int i = player.row + 1; i < maxRow; i++) {
        if (map[i][player.col] == TILE_PILLAR) 
            break;  
        if (map[i][player.col] == TILE_MONSTER) {
            map[i][player.col] = TILE_OPEN;  
            if (i - 1 == player.row) 
            {
                map[i - 1][player.col] = TILE_MONSTER;  
            }
            map[i - 1][player.col] = TILE_MONSTER;  
        }
    }

    for (int j = player.col - 1; j >= 0; j--) {
        if (map[player.row][j] == TILE_PILLAR) 
            break;  
        if (map[player.row][j] == TILE_MONSTER) {
            map[player.row][j] = TILE_OPEN;  
            if (j + 1 == player.col) 
            {
                map[player.row][j + 1] = TILE_MONSTER;  
            }
            map[player.row][j + 1] = TILE_MONSTER;  
        }
    }

    for (int j = player.col + 1; j < maxCol; j++) {
        if (map[player.row][j] == TILE_PILLAR) 
            break; 
        if (map[player.row][j] == TILE_MONSTER) {
            map[player.row][j] = TILE_OPEN;  
            if (j - 1 == player.col) 
            {
                map[player.row][j - 1] = TILE_MONSTER; 
            }
            map[player.row][j - 1] = TILE_MONSTER; 
        }
    }
    if (map[player.row][player.col] == TILE_MONSTER) 
    {
        return true;
    }

    return false;

}
