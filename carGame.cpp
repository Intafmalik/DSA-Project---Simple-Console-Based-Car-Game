#include <iostream>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <queue>
#include <vector>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 26
#define WIN_WIDTH 60

using namespace std;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;

queue<pair<int, int>> enemyQueue;
vector<int> maxHeap;

char car[4][4] = {{' ', '#', '#', ' '},
                  {'#', '#', '#', '#'},
                  {' ', '#', '#', ' '},
                  {'#', '#', '#', '#'}};

int carPos = WIN_WIDTH / 2 + 20;
int score = 0;
int lives = 3;

void gotoxy(int x, int y)
{
    CursorPosition.X = x;
    CursorPosition.Y = y;
    SetConsoleCursorPosition(console, CursorPosition);
}

void setcursor(bool visible, DWORD size)
{
    if (size == 0)
        size = 100;
    CONSOLE_CURSOR_INFO lpCursor;
    lpCursor.bVisible = visible;
    lpCursor.dwSize = size;
    SetConsoleCursorInfo(console, &lpCursor);
}

void drawBorder()
{
    for (int i = 0; i < SCREEN_HEIGHT; i++)
    {
        for (int j = 0; j < 16; j++)
        {
            gotoxy(j + 20, i);
            cout << "#";
            gotoxy(WIN_WIDTH - j + 20, i);
            cout << "#";
        }
    }
    for (int i = 0; i < SCREEN_HEIGHT; i++)
    {
        gotoxy(SCREEN_WIDTH + 20, i);
        cout << "#";
    }
}

void genEnemy()
{
    if (enemyQueue.size() < 2)
    {
        int x, y = 1;
        bool validPosition = false;

        while (!validPosition)
        {
            x = 36 + rand() % 26;
            validPosition = true;

            queue<pair<int, int>> tempQueue = enemyQueue;
            while (!tempQueue.empty())
            {
                auto enemy = tempQueue.front();
                tempQueue.pop();
                if (abs(enemy.first - x) < 8)
                {
                    validPosition = false;
                    break;
                }
            }
        }

        enemyQueue.push({x, y});
    }
}

void drawEnemy()
{
    queue<pair<int, int>> tempQueue = enemyQueue;
    while (!tempQueue.empty())
    {
        auto enemy = tempQueue.front();
        tempQueue.pop();
        gotoxy(enemy.first, enemy.second);
        cout << "****";
        gotoxy(enemy.first, enemy.second + 1);
        cout << " ** ";
        gotoxy(enemy.first, enemy.second + 2);
        cout << "****";
        gotoxy(enemy.first, enemy.second + 3);
        cout << " ** ";
    }
}

void eraseEnemy()
{
    queue<pair<int, int>> tempQueue = enemyQueue;
    while (!tempQueue.empty())
    {
        auto enemy = tempQueue.front();
        tempQueue.pop();
        gotoxy(enemy.first, enemy.second);
        cout << "    ";
        gotoxy(enemy.first, enemy.second + 1);
        cout << "    ";
        gotoxy(enemy.first, enemy.second + 2);
        cout << "    ";
        gotoxy(enemy.first, enemy.second + 3);
        cout << "    ";
    }
}

void resetEnemy()
{
    queue<pair<int, int>> tempQueue;
    while (!enemyQueue.empty())
    {
        auto enemy = enemyQueue.front();
        enemyQueue.pop();

        if (enemy.second > SCREEN_HEIGHT - 4)
        {
            score++;
        }
        else
        {
            tempQueue.push(enemy);
        }
    }
    enemyQueue = tempQueue;
}

void drawCar()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            gotoxy(j + carPos, i + 22);
            cout << car[i][j];
        }
    }
}

void eraseCar()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            gotoxy(j + carPos, i + 22);
            cout << " ";
        }
    }
}

bool collision()
{
    queue<pair<int, int>> tempQueue = enemyQueue;
    while (!tempQueue.empty())
    {
        auto enemy = tempQueue.front();
        tempQueue.pop();
        if (enemy.second + 4 >= 23 && enemy.first + 4 - carPos >= 0 && enemy.first + 4 - carPos < 9)
        {
            return true;
        }
    }
    return false;
}

void gameover()
{
    system("cls");
    cout << endl;
    maxHeap.push_back(score);
    push_heap(maxHeap.begin(), maxHeap.end());

    cout << "\t\t--------------------------" << endl;
    cout << "\t\t-------- Game Over -------" << endl;
    if (maxHeap[0] == score)
    {
        cout << "\t\t-------- Congratulations -------" << endl;
        cout << "\t\t- You got high score: " << score << " -" << endl;
    }
    else
    {
        cout << "\t\t----- High Scored: " << maxHeap[0] << " ----" << endl;
        cout << "\t\t----- Your Scored: " << score << " ----" << endl;
    }
    cout << "\t\t--------------------------" << endl
         << endl;
    cout << "\t\tPress any key to go back to menu.";
    getch();
}

void updateScore()
{
    gotoxy(WIN_WIDTH + 26, 5);
    cout << "Score: " << score << endl;
}
void updatelives()
{
    gotoxy(WIN_WIDTH + 26, 12);
    cout << "lives: " << lives << endl;
}

void instructions()
{
    system("cls");
    cout << "Instructions";
    cout << "\n----------------";
    cout << "\n Avoid Cars by moving left or right. ";
    cout << "\n\n Press 'a' or arrow key to move left";
    cout << "\n Press 'd' or arrow key to move right";
    cout << "\n Press 'escape' to exit";
    cout << "\n\nPress any key to go back to menu";
    getch();
}

void play()
{
    carPos = WIN_WIDTH / 2 + 18;
    enemyQueue = queue<pair<int, int>>();
    score = 0;
    lives = 3;
    system("cls");
    drawBorder();
    updateScore();
    updatelives();

    gotoxy(WIN_WIDTH + 26, 2);
    cout << "Car Game";
    gotoxy(WIN_WIDTH + 25, 4);
    cout << "----------";
    gotoxy(WIN_WIDTH + 25, 6);
    cout << "----------";
    gotoxy(WIN_WIDTH + 26, 11);
    cout << "-------- ";
    gotoxy(WIN_WIDTH + 26, 13);
    cout << "-------- ";

    gotoxy(37, 5);
    cout << "Press any key to start";
    getch();
    gotoxy(37, 5);
    cout << "                      ";

    while (true)
    {
        if (kbhit())
        {
            char ch = getch();
            if (ch == 'a' || ch == 'A' || ch == 75)
            {
                if (carPos > 36)
                    carPos -= 4;
            }
            if (ch == 'd' || ch == 'D' || ch == 77)
            {
                if (carPos < 60)
                    carPos += 4;
            }
            if (ch == 27)
                break;
        }

        drawCar();
        drawEnemy();
        if (collision())
        {
            lives--;
            updatelives();
            if (lives == 0)
            {
                gameover();
                return;
            }
            else
            {
                eraseCar();
                carPos = WIN_WIDTH / 2 + 18;
                drawCar();
            }
        }
        Sleep(50);
        eraseCar();
        eraseEnemy();

        queue<pair<int, int>> tempQueue;
        while (!enemyQueue.empty())
        {
            auto enemy = enemyQueue.front();
            enemyQueue.pop();
            enemy.second += 1;

            tempQueue.push(enemy);
        }
        enemyQueue = tempQueue;

        resetEnemy();

        genEnemy();

        updateScore();
    }
}

int main()
{
    setcursor(0, 0);
    srand((unsigned)time(NULL));

    system("color e1");
    do
    {
        system("cls");
        gotoxy(10, 5);
        cout << " -------------------------- ";
        gotoxy(10, 6);
        cout << " |        Car Game        | ";
        gotoxy(10, 7);
        cout << " --------------------------";
        gotoxy(10, 9);
        cout << "1. Start Game";
        gotoxy(10, 10);
        cout << "2. Instructions";
        gotoxy(10, 11);
        cout << "3. Quit";
        gotoxy(10, 13);
        cout << "Select option: ";
        char op = getche();

        switch (op)
        {
        case '1':
            play();
            break;
        case '2':
            instructions();
            break;
        case '3':
            exit(0);
            break;
        default:
            break;
        }
    } while (true);

    return 0;
}