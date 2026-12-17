#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}
void showTitle() {
    cout << "==================================================================" << endl;
    cout << "                                                                  " << endl;
    cout << "   ####  #   #   ###   #   #  #####    ####   ###   #   #  ##### " << endl;
    cout << "  #      ##  #  #   #  #  #   #       #      #   #  ## ##  #     " << endl;
    cout << "   ###   # # #  #####  ###    ####    #  ##  #####  # # #  ####  " << endl;
    cout << "      #  #  ##  #   #  #  #   #       #   #  #   #  #   #  #     " << endl;
    cout << "  ####   #   #  #   #  #   #  #####    ####  #   #  #   #  ##### " << endl;
    cout << "                                                                  " << endl;
    cout << "==================================================================" << endl;
    cout << "                >>>  WELCOME TO SNAKE GAME  <<<                  " << endl;
    cout << "==================================================================" << endl;
}
void showMenu() {
    system("cls");
    hideCursor();
    showTitle();
    cout << endl;
    cout << "                    +----------------------+ " << endl;
    cout << "                    |      MAIN MENU       | " << endl;
    cout << "                    +----------------------+ " << endl;
    cout << "                    |  1. PLAY GAME        | " << endl;
    cout << "                    |  2. INSTRUCTIONS     | " << endl;
    cout << "                    |  3. ABOUT GAME       | " << endl;
    cout << "                    |  4. EXIT             | " << endl;
    cout << "                    +----------------------+ " << endl;
    cout << endl;
    cout << "                    Enter Your Choice (1-4): ";
}
void showInstructions() {
    system("cls");
    showTitle();
    cout << endl;
    cout << "  ------------------- INSTRUCTIONS -------------------" << endl;
    cout << "  W  = Move UP" << endl;
    cout << "  S  = Move DOWN" << endl;
    cout << "  A  = Move LEFT" << endl;
    cout << "  D  = Move RIGHT" << endl;
    cout << "  X  = Exit Game" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "  *  = Food  (Eat Food, Score +10)" << endl;
    cout << "  >  = Snake Head" << endl;
    cout << "  o  = Snake Body" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "  RULES:" << endl;
    cout << "  1. Don't Hit The Wall (#)" << endl;
    cout << "  2. Don't Eat Yourself" << endl;
    cout << "  3. Every Food Makes Snake 2 Blocks Longer" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "  Press Any Key To Go Back...";
    _getch();
}
void showAbout() {
    system("cls");
    showTitle();
    cout << endl;
    cout << "  --------------------- ABOUT ------------------------" << endl;
    cout << "  Game Name   : Snake Game" << endl;
    cout << "  Language    : C++" << endl;
    cout << "  Boundary    : 90 x 30 (Big Boundary)" << endl;
    cout << "  Snake       : o> Style" << endl;
    cout << "  Made With   : Functions, Loops, Conditions" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "  Press Any Key To Go Back...";
    _getch();
}
void playGame() {
    system("cls");
    hideCursor();
    srand((unsigned)time(0));
    int sx[500], sy[500];
    int len = 3;
    int fx = 60, fy = 10;
    int score = 0;
    char dir = 'd';
    bool over = false;
    sx[0] = 45; sy[0] = 15;
    sx[1] = 44; sy[1] = 15;
    sx[2] = 43; sy[2] = 15;
    for (int i = 0; i < 90; i++) cout << "#";
    cout << endl;
    for (int i = 0; i < 28; i++) {
        cout << "#";
        for (int j = 0; j < 88; j++) cout << " ";
        cout << "#" << endl;
    }
    for (int i = 0; i < 90; i++) cout << "#";
    cout << endl;
    while (!over) {
        gotoxy(fx, fy); cout << "*";
        for (int i = 0; i < len; i++) {
            gotoxy(sx[i], sy[i]);
            if (i == 0) {
                if (dir == 'd') cout << ">";
                else if (dir == 'a') cout << "<";
                else if (dir == 'w') cout << "^";
                else cout << "v";
            }
            else cout << "o";
        }
        gotoxy(0, 31);
        cout << " Score: " << score << " | Length: " << len << " | W A S D = Move | X = Exit ";
        if (_kbhit()) {
            char ch = _getch();
            if (ch == 'w' || ch == 'W') dir = 'w';
            if (ch == 's' || ch == 'S') dir = 's';
            if (ch == 'a' || ch == 'A') dir = 'a';
            if (ch == 'd' || ch == 'D') dir = 'd';
            if (ch == 'x' || ch == 'X') break;
        }
        Sleep(100);
        for (int i = 0; i < len; i++) {
            gotoxy(sx[i], sy[i]); cout << " ";
        }
        for (int i = len - 1; i > 0; i--) {
            sx[i] = sx[i - 1];
            sy[i] = sy[i - 1];
        }
        if (dir == 'w') sy[0]--;
        if (dir == 's') sy[0]++;
        if (dir == 'a') sx[0]--;
        if (dir == 'd') sx[0]++;
        if (sx[0] <= 0 || sx[0] >= 89 || sy[0] <= 0 || sy[0] >= 29) over = true;
        for (int i = 1; i < len; i++) {
            if (sx[0] == sx[i] && sy[0] == sy[i]) over = true;
        }
        if (sx[0] == fx && sy[0] == fy) {
            score += 10;
            len += 2;
            fx = 1 + rand() % 88;
            fy = 1 + rand() % 28;
            Beep(800, 100);
        }
    }
    system("cls");
    showTitle();
    cout << endl;
    cout << "                   GAME OVER!" << endl;
    cout << "                   Your Score: " << score << endl;
    cout << "                   Press Any Key..." << endl;
    _getch();
}
int main() {
    hideCursor();
    int choice;
    do {
        showMenu();
        cin >> choice;
        if (choice == 1) playGame();
        else if (choice == 2) showInstructions();
        else if (choice == 3) showAbout();
        else if (choice == 4) {
            system("cls");
            showTitle();
            cout << endl;
            cout << "Thanks For Playing! Good Bye..." << endl;
        }
        else {
            cout << "  Wrong Choice! Press Any Key...";
            _getch();
        }
    } while (choice != 4);
    return 0;
}