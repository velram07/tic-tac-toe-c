#include <stdio.h>

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

void displayBoard(void) {
    printf("\n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n\n", board[2][0], board[2][1], board[2][2]);
}

int checkWinner(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return 1;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return 1;
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return 1;

    return 0;
}

int checkDraw(void) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0;
        }
    }
    return 1;
}

int main(void) {
    int row, col, moves = 0;
    char player = 'X';

    printf("===== TIC-TAC-TOE GAME =====\n");
    printf("Enter row and column numbers from 1 to 3.\n");

    while (1) {
        displayBoard();
        printf("Player %c, enter row and column: ", player);

        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Please enter two numbers.\n");
            return 1;
        }

        if (row < 1 || row > 3 || col < 1 || col > 3) {
            printf("Invalid position. Try again.\n");
            continue;
        }

        if (board[row - 1][col - 1] == 'X' ||
            board[row - 1][col - 1] == 'O') {
            printf("Cell already occupied. Try again.\n");
            continue;
        }

        board[row - 1][col - 1] = player;
        moves++;

        if (checkWinner()) {
            displayBoard();
            printf("Player %c wins!\n", player);
            break;
        }

        if (checkDraw()) {
            displayBoard();
            printf("Game is a draw!\n");
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    printf("Total valid moves: %d\n", moves);
    return 0;
}
