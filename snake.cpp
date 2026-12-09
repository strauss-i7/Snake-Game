#include <iostream>
#include <conio.h>       // for _kbhit() and _getch()
#include <windows.h>     // for Sleep(), SetConsoleCursorPosition
#include <ctime>         // for srand(time(0))
using namespace std;

// Constants for screen size
const int WIDTH = 40;
const int HEIGHT = 20;

// Enum for directions
enum Dir { STOP = 0, LEFT, RIGHT, UP, DOWN };

// Base class for all game objects
class Obj {
public:
    int x, y;
    Obj(int x = 0, int y = 0) : x(x), y(y) {}
};

// Snake class with tail logic
class Snake : public Obj {
public:
    int tx[100], ty[100], len;
    Dir dir;

    Snake(int x = WIDTH / 2, int y = HEIGHT / 2) : Obj(x, y), len(0), dir(STOP) {}

    void move() {
        // Move tail
        for (int i = len; i > 0; i--) {
            tx[i] = tx[i - 1];
            ty[i] = ty[i - 1];
        }
        tx[0] = x;
        ty[0] = y;

        // Move head
        switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default:    break;
        }
    }

    bool selfHit() {
        for (int i = 0; i < len; i++)
            if (tx[i] == x && ty[i] == y)
                return true;
        return false;
    }

    void setDir(Dir d) { dir = d; }
};

// Fruit class
class Fruit : public Obj {
public:
    Fruit() { gen(); }

    void gen() {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }
};

// Clear console (without flicker)
void clr() {
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// Draw game board
void draw(Snake& s, Fruit& f, int score) {
    clr();

    // Top border
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << "\n";

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) cout << "#"; // Left border

            if (i == s.y && j == s.x)
                cout << "\033[0;32mO\033[0m"; // Snake head (green)
            else if (i == f.y && j == f.x)
                cout << "\033[0;31mF\033[0m"; // Fruit (red)
            else {
                bool body = false;
                for (int k = 0; k < s.len; k++) {
                    if (s.tx[k] == j && s.ty[k] == i) {
                        cout << "\033[0;32mo\033[0m"; // Snake tail
                        body = true;
                        break;
                    }
                }
                if (!body) cout << " ";
            }

            if (j == WIDTH - 1) cout << "#"; // Right border
        }
        cout << "\n";
    }

    // Bottom border
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << "\nScore: " << score << endl;
}

// Handle user input
void input(Snake& s) {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a': s.setDir(LEFT); break;
        case 'd': s.setDir(RIGHT); break;
        case 'w': s.setDir(UP); break;
        case 's': s.setDir(DOWN); break;
        case 'x': exit(0); // exit on 'x'
        }
    }
}

// Update game logic
void update(Snake& s, Fruit& f, int& score, bool& gameOver) {
    s.move();

    // Wall collision wrap-around
    if (s.x >= WIDTH) s.x = 0; else if (s.x < 0) s.x = WIDTH - 1;
    if (s.y >= HEIGHT) s.y = 0; else if (s.y < 0) s.y = HEIGHT - 1;

    // Fruit eaten
    if (s.x == f.x && s.y == f.y) {
        score += 10;
        f.gen();
        s.len++;
    }

    // Self collision
    if (s.selfHit()) gameOver = true;
}

int main() {
    srand(time(0)); // Initialize random seed

    Snake s;
    Fruit f;
    int score = 0;
    bool gameOver = false;

    while (!gameOver) {
        draw(s, f, score);
        input(s);
        update(s, f, score, gameOver);
        Sleep(100);
    }

    cout << "Game Over!\n";
    return 0;
}
