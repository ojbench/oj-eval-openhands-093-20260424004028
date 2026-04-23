#include <iostream>
#include <set>
#include <utility>
using namespace std;

const int SIZE = 10;
int grid[SIZE][SIZE];

// Directions: 0=UP, 1=RIGHT, 2=DOWN, 3=LEFT
const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

// Right turn: (dir + 1) % 4
// Straight: dir
// Left turn: (dir + 3) % 4
// U-turn: (dir + 2) % 4

bool isValid(int r, int c) {
    return r >= 0 && r < SIZE && c >= 0 && c < SIZE && grid[r][c] != 0;
}

int main() {
    int startR = -1, startC = -1;
    
    // Read input
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 4) {
                startR = i;
                startC = j;
                grid[i][j] = 1; // Treat starting position as empty
            }
        }
    }
    
    int r = startR, c = startC;
    int dir = 0; // Start facing UP
    int score = 0;
    
    // Track visited states (position + direction) to detect loops
    set<pair<pair<int, int>, int>> visited;
    
    while (true) {
        // Check for loop
        auto state = make_pair(make_pair(r, c), dir);
        if (visited.count(state)) {
            cout << "Silly Pacman" << endl;
            return 0;
        }
        visited.insert(state);
        
        // Check if current position has a dot
        if (grid[r][c] == 2) {
            score += 2;
            grid[r][c] = 1; // Eat the dot
        }
        
        // Try to move: Right turn > Straight > Left turn > U-turn
        int nextDir = -1;
        int nextR = -1, nextC = -1;
        
        // Try right turn
        int tryDir = (dir + 1) % 4;
        int tryR = r + dr[tryDir];
        int tryC = c + dc[tryDir];
        if (isValid(tryR, tryC)) {
            nextDir = tryDir;
            nextR = tryR;
            nextC = tryC;
        } else {
            // Try straight
            tryDir = dir;
            tryR = r + dr[tryDir];
            tryC = c + dc[tryDir];
            if (isValid(tryR, tryC)) {
                nextDir = tryDir;
                nextR = tryR;
                nextC = tryC;
            } else {
                // Try left turn
                tryDir = (dir + 3) % 4;
                tryR = r + dr[tryDir];
                tryC = c + dc[tryDir];
                if (isValid(tryR, tryC)) {
                    nextDir = tryDir;
                    nextR = tryR;
                    nextC = tryC;
                } else {
                    // Try U-turn
                    tryDir = (dir + 2) % 4;
                    tryR = r + dr[tryDir];
                    tryC = c + dc[tryDir];
                    if (isValid(tryR, tryC)) {
                        nextDir = tryDir;
                        nextR = tryR;
                        nextC = tryC;
                    } else {
                        // No valid move - stuck (shouldn't happen based on problem)
                        cout << score << endl;
                        return 0;
                    }
                }
            }
        }
        
        // Move to next position
        r = nextR;
        c = nextC;
        dir = nextDir;
        
        // Check if hit a ghost
        if (grid[r][c] == 3) {
            score -= 500;
            cout << score << endl;
            return 0;
        }
    }
    
    return 0;
}
