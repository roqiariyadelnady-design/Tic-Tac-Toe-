#include <iostream>
#include <string>
using namespace std;

struct Player {
    string name;
    char symbol;
    int wins;
};

void addPlayer(Player players[], int &count, char forbiddenSymbol = '\0');
void resetBoard(char board[3][3]);
void displayBoard(char board[3][3]);
bool makeMove(char board[3][3], char symbol);
void ComputerMove(char board[3][3], char symbol);
void CheckWin(char board[3][3], char symbol, bool &iswin);

int main() {
    char board[3][3];
    Player players[2];

    int count = 0;
    int choice;
    char playAgain;

    cout << "Choose game mode:\n";
    cout << "1. Player vs Player\n";
    cout << "2. Player vs Computer\n";
    cout << "Enter your choice: ";

    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cout << "Invalid choice! Enter 1 or 2: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    addPlayer(players, count);

    if (choice == 1) {
        addPlayer(players, count, players[0].symbol);
    }
    else {
        players[1].name = "Computer";
        players[1].wins = 0;

        if (players[0].symbol == 'X') {
            players[1].symbol = 'O';
        }
        else {
            players[1].symbol = 'X';
        }
    }

    do {
        resetBoard(board);

        int turn = 0;
        int moves = 0;
        bool iswin = false;

        while (!iswin && moves < 9) {
            displayBoard(board);

            cout << "\n" << players[turn].name
                 << " (" << players[turn].symbol << ")" << endl;

            if (choice == 2 && turn == 1) {
                ComputerMove(board, players[1].symbol);
                moves++;
            }
            else {
                if (makeMove(board, players[turn].symbol)) {
                    moves++;
                }
            }

            CheckWin(board, players[turn].symbol, iswin);

            if (iswin) {
                displayBoard(board);
                cout << "Winner: " << players[turn].name << endl;
                players[turn].wins++;
            }
            else if (moves == 9) {
                displayBoard(board);
                cout << "It's a Draw!\n";
            }
            else {
                turn = 1 - turn;
            }
        }

        cout << "\nScore Board:\n";
        cout << players[0].name << ": "
             << players[0].wins << endl;
        cout << players[1].name << ": "
             << players[1].wins << endl;

        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "Thanks for playing!\n";

    return 0;
}

void addPlayer(Player players[], int &count, char forbiddenSymbol) {
    cout << "Enter player name: ";
    getline(cin >> ws, players[count].name);

    cout << "Enter player symbol (X or O): ";
    cin >> players[count].symbol;

    while (true) {
        if (players[count].symbol == 'x') {
            players[count].symbol = 'X';
        }
        else if (players[count].symbol == 'o') {
            players[count].symbol = 'O';
        }

        if ((players[count].symbol == 'X' ||
             players[count].symbol == 'O') &&
             players[count].symbol != forbiddenSymbol) {
            break;
        }

        cout << "Invalid or used symbol! Enter X or O: ";
        cin >> players[count].symbol;
    }

    players[count].wins = 0;
    count++;
}

void resetBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '-';
        }
    }
}

void displayBoard(char board[3][3]) {
    cout << "\nGame Board:\n";

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

bool makeMove(char board[3][3], char symbol) {
    int rows, cols;

    while (true) {
        cout << "Enter row and column (0-2): ";

        if (!(cin >> rows >> cols)) {
            cout << "Invalid input! Enter numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        if (rows < 0 || rows > 2 || cols < 0 || cols > 2) {
            cout << "The place is not found!\n";
        }
        else if (board[rows][cols] != '-') {
            cout << "The place is not available!\n";
        }
        else {
            board[rows][cols] = symbol;
            return true;
        }
    }
}

void ComputerMove(char board[3][3], char symbol) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '-') {
                board[i][j] = symbol;

                cout << "Computer played at: "
                     << i << " " << j << endl;

                return;
            }
        }
    }
}

void CheckWin(char board[3][3], char symbol, bool &iswin) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {
            iswin = true;
        }

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol) {
            iswin = true;
        }
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        iswin = true;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        iswin = true;
    }
}
