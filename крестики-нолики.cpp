#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

char field[3][3];

struct Player
{
    string name;
    int wins;
};

Player players[10];
int playerCount = 0;

string history[100];
int historyCount = 0;

void clearField()
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            field[i][j] = ' ';
}

void drawField()
{
    cout << "\n";
    for (int i = 0; i < 3; i++)
    {
        cout << " ";
        for (int j = 0; j < 3; j++)
        {
            cout << field[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char p)
{
    for (int i = 0; i < 3; i++)
    {
        if (field[i][0] == p && field[i][1] == p && field[i][2] == p) return true;
        if (field[0][i] == p && field[1][i] == p && field[2][i] == p) return true;
    }

    if (field[0][0] == p && field[1][1] == p && field[2][2] == p) return true;
    if (field[0][2] == p && field[1][1] == p && field[2][0] == p) return true;

    return false;
}

bool checkDraw()
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (field[i][j] == ' ')
                return false;
    return true;
}

void computerMove()
{
    int r, c;
    do 
    {
        r = rand() % 3;
        c = rand() % 3;
    } while (field[r][c] != ' ');
    field[r][c] = 'O';
}

int findPlayer(string name)
{
    for (int i = 0; i < playerCount; i++)
        if (players[i].name == name)
            return i;

    players[playerCount].name = name;
    players[playerCount].wins = 0;
    return playerCount++;
}

void playPvP()
{
    string p1, p2;
    cout << "Ім'я гравця X: ";
    cin >> p1;
    cout << "Ім'я гравця O: ";
    cin >> p2;

    int i1 = findPlayer(p1);
    int i2 = findPlayer(p2);

    clearField();
    char current = 'X';

    while (true)
    {
        drawField();
        int r, c;
        cout << "Хід гравця " << current << " (рядок і стовпець): ";
        cin >> r >> c;

        if (r < 0 || r > 2 || c < 0 || c > 2 || field[r][c] != ' ')\
        {
            cout << "Некоректний хід\n";
            continue;
        }

        field[r][c] = current;

        if (checkWin(current))
        {
            drawField();
            cout << "Переміг " << current << "!\n";
            history[historyCount++] = "PvP: переміг " + string(1, current);
            if (current == 'X') players[i1].wins++;
            else players[i2].wins++;
            break;
        }

        if (checkDraw()) 
        {
            drawField();
            cout << "Нічия!\n";
            history[historyCount++] = "PvP: нічия";
            break;
        }

        current = (current == 'X') ? 'O' : 'X';
    }
}

void playPvC()
{
    string name;
    cout << "Введіть ім'я гравця: ";
    cin >> name;

    int idx = findPlayer(name);

    clearField();
    char current = 'X';

    while (true)
    {
        drawField();

        if (current == 'X')
        {
            int r, c;
            cout << "Ваш хід: ";
            cin >> r >> c;

            if (r < 0 || r > 2 || c < 0 || c > 2 || field[r][c] != ' ')
            {
                cout << "Некоректний хід\n";
                continue;
            }
            field[r][c] = 'X';
        }
        else
        {
            computerMove();
        }

        if (checkWin(current))
        {
            drawField();
            if (current == 'X')
            {
                cout << "Ви перемогли!\n";
                players[idx].wins++;
                history[historyCount++] = "PvC: переміг гравець";
            }
            else
            {
                cout << "Переміг комп'ютер\n";
                history[historyCount++] = "PvC: переміг комп'ютер";
            }
            break;
        }

        if (checkDraw())
        {
            drawField();
            cout << "Нічия!\n";
            history[historyCount++] = "PvC: нічия";
            break;
        }

        current = (current == 'X') ? 'O' : 'X';
    }
}

void showRating()
{
    cout << "\nРЕЙТИНГ ГРАВЦІВ:\n";
    for (int i = 0; i < playerCount; i++)
        cout << players[i].name << " — " << players[i].wins << " перемог\n";
}

void showHistory()
{
    cout << "\nІСТОРІЯ ІГОР:\n";
    for (int i = 0; i < historyCount; i++)
        cout << history[i] << endl;
}

int main() 
{
    srand(time(0));
    int choice;

    do
    {
        cout << "\n1. Гравець проти гравця";
        cout << "\n2. Гравець проти комп'ютера";
        cout << "\n3. Рейтинг гравців";
        cout << "\n4. Історія ігор";
        cout << "\n0. Вихід\n";
        cin >> choice;

        switch (choice) 
        {
        case 1: playPvP(); break;
        case 2: playPvC(); break;
        case 3: showRating(); break;
        case 4: showHistory(); break;
        }
    } while (choice != 0);

    return 0;
}