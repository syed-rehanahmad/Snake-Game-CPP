#include <iostream>
#include <conio.h>
#include <windows.h>
#include <fstream>
#include <ctime>

using namespace std;

// Function Prototypes
void menu();
void startGame();
void instructions();
void highScores();
void gotoxy(int x, int y);

void setup();
void drawTable();
void input();
void logic();
void saveScore(int* s);
void hideCursor();
void showCursor();

// Global Variables
bool gameOver;

const int width = 25;
const int height = 20;

int x, y, prevX, prevY;
int fruitX, fruitY;
int score;
int oldTailX = 0;
int oldTailY = 0;

int tailX[2000];
int tailY[2000];
int nTail = 0; // current length

char direction = ' ';
int choice;

// Main Function
int main() {

    srand(time(0)); // this is for random fruit position everytime

    while (true)
    {
        menu();

        if (choice == 4)
        {
            break;
        }
    }

    return 0;
}

// Menu
void menu()
{

    system("cls");

    cout << "= === === === === === == ==\n";
    cout << "         SNAKE GAME\n";
    cout << "= === === === === === == ==\n\n\n\n";
    cout << "---------------------------------\n";
    cout << "     Developed By Syed Rehan Ahmad\n";
    cout << "     L1F25BSCS0634\n";
    cout << "---------------------------------\n\n";
    cout << "1. Start Game\n";
    cout << "2. Instructions\n";
    cout << "3. High Scores\n";
    cout << "4. Exit\n";

    cout << "\nEnter Choice: ";
    cin >> choice;

    switch (choice)
    {
    case 1:
        hideCursor();
        startGame();
        break;

    case 2:
        instructions();
        break;

    case 3:
        highScores();
        break;

    case 4:
        cout << "\nGood Bye!\n";
        break;

    default:
        cout << "\nInvalid Choice!\n";
        system("pause");
    }
}

// Setup Game
void setup()
{
    gameOver = false;

    x = height / 2;
    y = width / 2;

    fruitX = 1 + rand() % (height - 2);
    fruitY = 1 + rand() % (width - 2);
    score = 0;
    nTail = 0;

    direction = ' ';
}

// the table
void drawTable()
{
    system("cls");

    for (int i = 0; i < width + 2; i++)
    {
        cout << "#";
    }
    cout << "\n";

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0)
            {
                cout << "#";
            }
            cout << " ";

            if (j == width - 1)
            {
                cout << "#";
            }
        }
        cout << "\n";
    }

    for (int i = 0; i < width + 2; i++)
    {
        cout << "#";
    }

    cout << "\nScore: " << score;
    cout << "\nUse W A S D Keys";
    cout << "\nPress X To Exit";
}

void drawCharacters()
{

    // Snake Head
    gotoxy(prevY, prevX);
    cout << " ";
    gotoxy(y, x);
    cout << "O";

    // Fruit
    gotoxy(fruitY, fruitX);
    cout << "F";
    if (nTail > 0)
    {
        gotoxy(oldTailY, oldTailX);
        cout << " ";
    }

    for (int k = 0; k < nTail; k++)
    {
        gotoxy(tailY[k], tailX[k]);
        cout << "o";
    }
}

// Keyboard Input
void input()
{
    if (_kbhit()) //(kbhit function to check if a key has been pressed or not  (included in library conio.h)
    {
        char key = _getch();

        switch (key)
        {
        case 'a':
        case 'A':
            direction = 'a';
            break;

        case 'd':
        case 'D':
            direction = 'd';
            break;

        case 'w':
        case 'W':
            direction = 'w';
            break;

        case 's':
        case 'S':
            direction = 's';
            break;

        case 'x':
        case 'X':
            gameOver = true;
            break;
        }
    }
}

// Game Logic
void logic()
{
    if (nTail > 0)
    {
        oldTailX = tailX[nTail - 1];
        oldTailY = tailY[nTail - 1];
    }
    //  For Moving Tail
    for (int i = nTail; i > 0; i--)
    {
        tailX[i] = tailX[i - 1];
        tailY[i] = tailY[i - 1];
    }

    tailX[0] = x;
    tailY[0] = y;
    prevX = x, prevY = y;

    // For Moving Head
    switch (direction)
    {
    case 'a':
        y--;
        break;

    case 'd':
        y++;
        break;

    case 'w':
        x--;
        break;

    case 's':
        x++;
        break;
    }

    // Wall Collision
    if (x < 1 || x >= height || y < 1 || y >= width)
    {
        gameOver = true;
    }
    // Tail Collision
    for (int i = 0; i < nTail; i++)
    {
        if (x == tailX[i] && y == tailY[i])
        {
            gameOver = true;
        }
    }

    // Fruit Collision
    if (x == fruitX && y == fruitY)
    {
        score += 10;

        fruitX = 1 + rand() % (height - 2);
        fruitY = 1 + rand() % (width - 2);

        nTail++;
    }
}

// Pointer + File Handling
void saveScore(int* s)
{
    ofstream file("score.txt", ios::app);

    if (file.is_open())
    {
        file << *s << endl;
    }

    file.close();
}

// Start Game
void startGame()
{
    setup();
    drawTable();

    while (!gameOver)
    {
        input();
        logic();
        drawCharacters();


        Sleep(120);
    }
    showCursor();
    system("cls");

    cout << "\n\n===== GAME OVER =====";
    cout << "\nFinal Score: " << score << endl;

    saveScore(&score);

    cout << "\n\nPress R to Restart";
    cout << "\nPress M to Return to Menu";


    char key;

    while (true)
    {
        key = _getch();

        if (key == 'r' || key == 'R')
        {
            startGame();   // Restart game
            return;
        }

        if (key == 'm' || key == 'M')
        {
            return;        // Return to menu
        }
    }
}

// Instructions
void instructions()
{
    system("cls");

    cout << "===== INSTRUCTIONS =====\n\n";
    cout << "W = Move Up\n";
    cout << "S = Move Down\n";
    cout << "A = Move Left\n";
    cout << "D = Move Right\n";
    cout << "X = Exit Game\n\n";
    cout << "Eat Fruits (F) To Gain Score.\n";
    cout << "Avoid Walls And Your Tail.\n";

    system("pause");
}

// High Scores
void highScores()
{
    system("cls");

    ifstream file("score.txt");

    int value;

    cout << "===== HIGH SCORES =====\n\n";

    if (!file)
    {
        cout << "No Scores Found.\n";
    }
    else
    {
        while (file >> value)
        {
            cout << value << endl;
        }
    }

    file.close();

    system("pause");
}

void gotoxy(int x, int y)
{
    COORD coordinates;
    coordinates.X = x;
    coordinates.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}

void hideCursor() {
    cout << "\033[?25l";
}

void showCursor() {
    cout << "\033[?25h";
}