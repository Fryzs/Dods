#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

int matrix = 10;
vector<int> Dx = { 1, 0, -1, 0 };
vector<int> Dy = { 0, 1, 0, -1 };
vector<vector<int>> GameArea(matrix, vector<int>(matrix, 0));
vector<vector<bool>> Data(matrix, vector<bool>(matrix, true));
// Точки, за які вже нараховано очки (щоб не рахувати їх повторно).
vector<vector<bool>> Captured(matrix, vector<bool>(matrix, false));
vector<vector<int>> CordDots;
int EnemyPlayer = 2;
int Player = 1;
int ScoreFPl = 0;
int ScoreSPl = 0;
int PlX, PlY;

// Перевірка меж
bool isValid(int x, int y, int matrix) {
    return x >= 0 && x < matrix && y >= 0 && y < matrix;
}

// Повторне заповнення
void FillTrue(vector<vector<bool>>& Data) {
    for (int i = 0; i < matrix; i++) {
        for (int j = 0; j < matrix; j++) {
            Data[i][j] = true;
        }
    }
}
//Очищення консолі
void clearConsole() {
    system("cls");
}

// Зчитує ціле число. Раніше нечисловий ввід лишав cin у стані помилки,
// і Step викликав сам себе нескінченно, аж до переповнення стеку.
int ReadInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        cout << "Please enter a number." << endl;
    }
}
// Перевіра чи точка оточена з 4 сторін
bool IsRomb(int x, int y, const vector<vector<int>>& GameArea, int Player) {
    int HowOne = 0;
    for (int i = 0; i < 4; i++) {
        int nx = x + Dx[i];
        int ny = y + Dy[i];
        if (isValid(nx, ny, matrix) && GameArea[nx][ny] == Player) {
            HowOne++;
        }
    }
    return HowOne == 4;
}

// Основна функція для перевірки замкнутої фігури
bool IsValidFigureBig(int x, int y, vector<vector<bool>>& Data, const vector<vector<int>>& GameArea, int Player) {
    int HowOne = 0, HowFalse = 0;
    bool Check = false;

    if (!isValid(x, y, matrix) || !Data[x][y]) {
        return false;
    }

    // Перевіряємо 4 сусіди
    for (int i = 0; i < 4; i++) {
        int nx = x + Dx[i];
        int ny = y + Dy[i];
        if (isValid(nx, ny, matrix)) {
            if (GameArea[nx][ny] != Player) {
                for (int j = 0; j < 4; j++) {
                    int nnx = nx + Dx[j];
                    int nny = ny + Dy[j];
                    if (isValid(nnx, nny, matrix) && GameArea[nnx][nny] == Player) {
                        HowOne++;
                    }
                }if (HowOne != 0) {
                    if (HowOne != 3 && Data[nx][ny]) {
                        Data[nx][ny] = false;
                        IsValidFigureBig(nx, ny, Data, GameArea, Player);
                    }
                    else {
                        HowFalse++;
                    }
                    if (HowFalse >= 2) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
//Коли тільки 2 точки
bool IsValidFigureSmall(int x, int y,  vector<vector<int>>& GameArea, int Player, int EnemyPlayer) {
    int HowPlayerOne = 0;
    int HowPlayerSec = 0;
    for (int i = 0; i < 4; i++) {
        int nx = x + Dx[i];
        int ny = y + Dy[i];
        if (isValid(nx, ny, matrix)) {

            if (GameArea[nx][ny] == Player) {
                HowPlayerOne++;
            }
            if (GameArea[nx][ny] == EnemyPlayer) {
                for (int j = 0; j < 4; j++) {
                    int nnx = nx + Dx[j];
                    int nny = ny + Dy[j];
                    if (isValid(nnx, nny, matrix)) {
                        if (GameArea[nnx][nny] == Player) {
                            HowPlayerSec++;
                        }
                    }
                }
            }

        }
       
    }
    return (HowPlayerOne == 3 && HowPlayerSec == 3);
}
// Рахуємо кількість точок в фігурі
int CountTwosInsideFigure(int x, int y, vector<vector<bool>>& Data, const vector<vector<int>>& GameArea, int Player, int EnemyPlayer) {

    // Якщо точка поза межами або не є частиною фігури (0), або вже відвідана
    if (!isValid(x, y, matrix) || GameArea[x][y] == EnemyPlayer || Data[x][y]) {
        return 0;
    }

    // Відмічаємо клітинку як відвідану
    Data[x][y] = true;

    int count = 0;

    // Якщо клітинка має значення "2", додаємо до лічильника
    if (GameArea[x][y] == Player) {
        count++;
    }

    // Обходимо тільки сусідів, які є частиною фігури (мають значення "1" або "2")
    for (int i = 0; i < 4; i++) {
        int nx = x + Dx[i];
        int ny = y + Dy[i];

        if (isValid(nx, ny, matrix) && (GameArea[nx][ny] == 0 || GameArea[nx][ny] == Player)) {
            count += CountTwosInsideFigure(nx, ny, Data, GameArea, EnemyPlayer, Player);
        }
    }
    FillTrue(Data);
    return count;
}

// Ставимо точку (цикл замість рекурсії при неправильному ході)
void Step(vector<vector<int>>& GameArea, int Player) {
    const string who = "(" + to_string(Player) + ") ";
    while (true) {
        PlX = ReadInt(who + "Enter your X coordinate: ");
        PlY = ReadInt(who + "Enter your Y coordinate: ");
        if (isValid(PlX, PlY, matrix) && GameArea[PlX][PlY] == 0) {
            GameArea[PlX][PlY] = Player;
            return;
        }
        cout << "Invalid move. Please try again." << endl;
    }
}

// Пошук точок противника поруч
vector<vector<int>> Serch(int x, int y, int EnemyPlayer) {
    vector<vector<int>> result(4, vector<int>(2, -1));
    int Cordenats = 0;
    for (int i = 0; i < 4; i++) {
        int nx = x + Dx[i];
        int ny = y + Dy[i];
        if (isValid(nx, ny, matrix) && GameArea[nx][ny] == EnemyPlayer) {
            result[Cordenats][0] = nx;
            result[Cordenats][1] = ny;
            Cordenats++;
        }
    }
    return result;
}

// Вивод масиву
void DisplayGameArea(const vector<vector<int>> GameArea) {
    cout << "(1)Score:  " << ScoreFPl << endl;
    cout << "(2)Score:  " << ScoreSPl << endl;
    cout << "(hold F3 while finishing a round to return to the menu)" << endl;
    cout << "    ";
    for (int i = 0; i < matrix; i++) {
        cout << "x ";
    }

    cout << endl;
    cout << "    ";
    for (int i = 0; i < matrix; i++) {
        cout << i << " ";
    }
    cout << endl;
    cout << "   ";
    for (int i = 0; i < matrix; i++) {
        cout << " _";
    }
    cout << endl;

    for (int i = 0; i < matrix; i++) {
        cout << "y" << i << " |";
        for (int j = 0; j < matrix; j++) {
            cout << GameArea[j][i] << " ";
        }
        cout << endl;
    }
}

int GameCore(int x, int y) {
    // Уже захоплена точка не дає очок удруге (раніше кожен наступний хід
    // поруч з оточеною точкою знову додавав очки).
    if (Captured[x][y]) {
        return 0;
    }

    int points = 0;
    if (IsRomb(x, y, GameArea, Player)) {
        points = 1;
    }
    else if (IsValidFigureSmall(x, y, GameArea, Player, EnemyPlayer)) {
        points = 2;
    }
    else if (IsValidFigureBig(x, y, Data, GameArea, Player)) {
        FillTrue(Data);
        points = CountTwosInsideFigure(x, y, Data, GameArea, Player, EnemyPlayer);
    }
    FillTrue(Data);

    if (points > 0) {
        Captured[x][y] = true;
    }
    return points;
}

void  StepGame(int &Player, int &EnemyPlayer) {
    while (!(GetAsyncKeyState(VK_F3) & 0x8000)) {
        clearConsole();
        DisplayGameArea(GameArea);
        Step(GameArea, Player);
        CordDots = Serch(PlX, PlY, EnemyPlayer);
        for (int i = 0; i < 4; i++) {
            if (CordDots[i][0] >= 0) {
                ScoreFPl += GameCore(CordDots[i][0], CordDots[i][1]);
            }
        }
        Player = 2;
        EnemyPlayer = 1;
        ScoreSPl += GameCore(PlX, PlY);

        clearConsole();
        DisplayGameArea(GameArea);
        Step(GameArea, Player);
        CordDots = Serch(PlX, PlY, EnemyPlayer);
        for (int i = 0; i < 4; i++) {
            if (CordDots[i][0] >= 0) {
                ScoreSPl += GameCore(CordDots[i][0], CordDots[i][1]);
            }
        }
        Player = 1;
        EnemyPlayer = 2;
        ScoreFPl += GameCore(PlX, PlY);
    }
 

}

// Нова гра починається з чистого поля і нульового рахунку
void ResetGame() {
    for (int i = 0; i < matrix; i++) {
        for (int j = 0; j < matrix; j++) {
            GameArea[i][j] = 0;
            Captured[i][j] = false;
        }
    }
    FillTrue(Data);
    ScoreFPl = 0;
    ScoreSPl = 0;
    Player = 1;
    EnemyPlayer = 2;
}

void Menu() {
    while (true) {
        cout << "              Dots Game\n";
        cout << "1. Start\n";
        cout << "0. Exit\n";
        int choice = ReadInt("Enter your choice: ");
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            ResetGame();
            StepGame(Player, EnemyPlayer);
            clearConsole();
        }
    }
}

int main() {
    Menu();
    return 0;
}
