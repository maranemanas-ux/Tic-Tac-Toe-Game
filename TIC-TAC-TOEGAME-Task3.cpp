#include <iostream>
using namespace std;

char board[9];

// Initialize board with numbers 1–9
void initializeBoard() {
    for (int i = 0; i < 9; i++)
        board[i] = '1' + i;
}

// Display the board
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << board[i];
        if ((i + 1) % 3 != 0)
            cout << " |";
        else if (i != 8)
            cout << "\n---+---+---\n";
    }
    cout << "\n";
}

// Check for win
bool checkWin(char player) {
    int winCombos[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, // rows
        {0,3,6}, {1,4,7}, {2,5,8}, // columns
        {0,4,8}, {2,4,6}           // diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[winCombos[i][0]] == player &&
            board[winCombos[i][1]] == player &&
            board[winCombos[i][2]] == player)
            return true;
    }
    return false;
}

// Check for draw
bool checkDraw() {
    for (int i = 0; i < 9; i++)
        if (board[i] != 'X' && board[i] != 'O')
            return false;
    return true;
}

int main() {
    char currentPlayer = 'X';
    int choice;
    char playAgain;

    do {
        initializeBoard();
        bool gameOver = false;

        cout << "\nWelcome to Tic-Tac-Toe!\n";
        displayBoard();

        while (!gameOver) {
            cout << "\nPlayer " << currentPlayer << ", enter a number (1-9): ";
            cin >> choice;

            if (choice < 1 || choice > 9 || 
                board[choice - 1] == 'X' || board[choice - 1] == 'O') {
                cout << "❌ Invalid move. Try again.\n";
                continue;
            }

            board[choice - 1] = currentPlayer;
            displayBoard();

            if (checkWin(currentPlayer)) {
                cout << "\n🎉 Player " << currentPlayer << " wins!\n";
                gameOver = true;
            } else if (checkDraw()) {
                cout << "\n😐 It's a draw!\n";
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThanks for playing! 👋\n";
    return 0;
}