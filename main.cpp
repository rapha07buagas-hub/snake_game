// Names: Raphaella Jane C. Buagas and Candace Anne C. Gomez

#include <iostream>
#include <conio.h>
#include <windows.h>
#undef max   
#include <fstream>
#include <limits>
#include <string>
#include <ctime>

using namespace std;

// ================= UTILITY CLASS =================
class ConsoleHelper {
public:
    static void gotoxy(int x, int y) {
        COORD coord = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }

    static void setColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    static void hideCursor() {
        HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(out, &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(out, &cursorInfo);
    }
};

// ================= SCORE MANAGER =================
class ScoreManager {
public:
    void saveScore(const string& name, int score) {
        ofstream file("scores.txt", ios::app);
        if (file.is_open()) {
          
            file << name << " " << score << endl;
            file.close();
        }
    }

    void showScores() {
        while (true) {
            system("cls");
            ifstream file("scores.txt");
            string line;
            bool hasScores = false;

            cout << "\n=== SCORE HISTORY ===\n\n";

        
            while (getline(file, line)) {
                if (line.empty()) continue;
                cout << line << endl;
                hasScores = true;
            }
            file.close();

            if (!hasScores) cout << "No scores saved yet.\n";

            cout << "\nOptions:\n";
            cout << "A. Clear all scores\n";
            cout << "B. Back to menu\n";
            cout << "Choice: ";

            char ch = _getch();
            if (ch == 'a' || ch == 'A') {
                ofstream file("scores.txt", ios::trunc);
                file.close();
                cout << "\nAll scores cleared! Press any key to continue...";
                _getch();
            }
            else if (ch == 'b' || ch == 'B') {
                break;
            }
        }
    }
};

// ================= SNAKE GAME =================
class SnakeGame {
private:
    bool gameOver;
    int width, height;
    int x, y, fruitX, fruitY, score;
    int tailX[100], tailY[100];
    int nTail;
    int speed;

    enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
    Direction dir;

public:
    SnakeGame(int w, int h, int spd) : width(w), height(h), speed(spd) {}

    void setup() {
        gameOver = false;
        dir = RIGHT;
        x = width / 2;
        y = height / 2;

        fruitX = rand() % (width - 2) + 1;
        fruitY = rand() % (height - 2) + 1;

        score = 0;
        nTail = 0;
    }

    void draw() {
        ConsoleHelper::gotoxy(0, 0);
        ConsoleHelper::setColor(11);

        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl;

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (j == 0) cout << "#";

                if (i == y && j == x) {
                    ConsoleHelper::setColor(10);
                    cout << "O";
                }
                else if (i == fruitY && j == fruitX) {
                    ConsoleHelper::setColor(12);
                    cout << "F";
                }
                else {
                    bool printed = false;
                    for (int k = 0; k < nTail; k++) {
                        if (tailX[k] == j && tailY[k] == i) {
                            ConsoleHelper::setColor(10);
                            cout << "o";
                            printed = true;
                            break;
                        }
                    }
                    if (!printed) {
                        ConsoleHelper::setColor(7);
                        cout << " ";
                    }
                }

                if (j == width - 1) { ConsoleHelper::setColor(11); cout << "#"; }
            }
            cout << endl;
        }

        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl;

        ConsoleHelper::setColor(14);
        cout << "Score: " << score << endl;
    }

    void input() {
        if (_kbhit()) {
            switch (_getch()) {
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT) dir = RIGHT; break;
            case 'w': if (dir != DOWN) dir = UP; break;
            case 's': if (dir != UP) dir = DOWN; break;
            case 'x': gameOver = true; break;
            }
        }
    }

    void logic() {
        int prevX = tailX[0], prevY = tailY[0], prev2X, prev2Y;
        tailX[0] = x; tailY[0] = y;

        for (int i = 1; i < nTail; i++) {
            prev2X = tailX[i]; prev2Y = tailY[i];
            tailX[i] = prevX; tailY[i] = prevY;
            prevX = prev2X; prevY = prev2Y;
        }

        switch (dir) {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
        default: break;
        }

        if (x >= width || x < 0 || y >= height || y < 0) gameOver = true;

        for (int i = 0; i < nTail; i++)
            if (tailX[i] == x && tailY[i] == y) gameOver = true;

        if (x == fruitX && y == fruitY) {
            score += 10;
            fruitX = rand() % (width - 2) + 1;
            fruitY = rand() % (height - 2) + 1;
            nTail++;
        }
    }

    void run() {
        setup();
        ConsoleHelper::hideCursor();

        while (!gameOver) {
            draw();
            input();
            logic();
            Sleep(speed);
        }

       
        system("cls");
        ConsoleHelper::setColor(10);
        cout << R"(
           /^\/^\
         _|__|  O|
\/     /~     \_/ \
 \____|__________/  \
        \_______      \
                `\     \                 
                  |     |                  
                 /      /                    
                /     /                       
              /      /                        
             /     /                             
           /     /             _----_            
          /     /           _-~      ~-_         
         (      (        _-~    _--_    ~-_     
          \      ~-____-~    _-~    ~-_    ~-_-~
            ~-_           _-~          ~-_       
        =====================================)";
        ConsoleHelper::setColor(12);
        cout << "\n================ GAME OVER ================\n";
        ConsoleHelper::setColor(14);
        cout << "\nScore: " << score << "\n\n";
        ConsoleHelper::setColor(7);
        cout << "Press any key to continue...";
        _getch();
    }

    int getScore() { return score; }
};

// ================= MENU =================
class Menu {
public:
    int show() {
        int choice;
        cout << "\n=== SNAKE GAME ===\n";
        cout << "1. Play Game\n2. View Scores\n3. Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    int difficulty() {
        int choice;
        cout << "\nSelect Difficulty:\n";
        cout << "1. Easy \n";
        cout << "2. Medium\n";
        cout << "3. Hard \n";
        cout << "4. Extreme \nChoice: ";
        cin >> choice;

        switch (choice) {
        case 1: return 120;
        case 2: return 80;
        case 3: return 50;
        case 4: return 20;
        default: return 80;
        }
    }

    pair<int, int> boardSize(int diffChoice) {
        switch (diffChoice) {
        case 1: return { 50, 25 };
        case 2: return { 45, 22 };
        case 3: return { 40, 20 };
        case 4: return { 35, 18 };
        default: return { 40, 20 };
        }
    }
};

// ================= MAIN =================
int main() {
    system("chcp 65001");
    srand((unsigned int)time(0));

    Menu menu;
    ScoreManager sm;

    while (true) {
        system("cls");
        int choice = menu.show();

        if (choice == 1) {
            system("cls");
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            string name;
            cout << "Enter your name: ";
            getline(cin, name);

            int speed = menu.difficulty();
            int diffChoice = (speed == 120) ? 1 : (speed == 80) ? 2 : (speed == 50) ? 3 : 4;
            auto size = menu.boardSize(diffChoice);

            SnakeGame game(size.first, size.second, speed);
            game.run();
            sm.saveScore(name, game.getScore());

            cout << "\nScore saved! Press any key to continue...";
            _getch();
        }
        else if (choice == 2) sm.showScores();
        else break;
    }

    return 0;
}