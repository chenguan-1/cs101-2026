#include <iostream>
#include <limits>
#include <cstdlib>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int player;

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void drawBoard() {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X)  -  Player 2 (O)" << endl << endl;

        for (int i = 0; i < 3; i++) {
            cout << "     █     █     " << endl;
            cout << "  " << board[i * 3] << "  █  " << board[i * 3 + 1] << "  █  " << board[i * 3 + 2] << "  " << endl;
            cout << "     █     █     " << endl;
            if (i < 2) {
                cout << "▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄" << endl;
            }
        }
        cout << endl;
    }
    int checkWin() {
        const int winPatterns[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, 
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, 
            {0, 4, 8}, {2, 4, 6}             
        };

        for (int i = 0; i < 8; i++) {
            int a = winPatterns[i][0];
            int b = winPatterns[i][1];
            int c = winPatterns[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return 1;
            }
        }

        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                return -1; 
            }
        }

        return 0; 
    }

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = '1' + i;
        }
        player = 1;
    }

    void run() {
        int status = -1;
        int choice;

        while (status == -1) {
            clearScreen();
            drawBoard();

            char mark = (player == 1) ? 'X' : 'O';
            cout << "Player " << player << ", 請輸入『1~9』的數字： ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "請重新輸入下一步" << endl;
                continue;
            }

            if (choice >= 1 && choice <= 9 && board[choice - 1] == ('0' + choice)) {
                board[choice - 1] = mark;
                status = checkWin();
                if (status == -1) {
                    player = (player == 1) ? 2 : 1;
                }
            } else {
                cout << "請重新輸入下一步" << endl;
            }
        }

        clearScreen();
        drawBoard();

        if (status == 1) {
            cout << "==>Player " << player << " win " << endl;
        } else {
            cout << "==>Game draw " << endl;
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}
