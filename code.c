//Game Minesweeper
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>  

//macro define basic parameters
#define SIZE 8
#define MINES 10

int board[SIZE][SIZE];    // -1 for mine, 0-8 for adjacent mine count
int visible[SIZE][SIZE];  // 0: hidden, 1: revealed, 2: flagged

void init_game() {
    // Clear the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
            visible[i][j] = 0;
        }
    }
    
    // Plant mines randomly
    srand(time(NULL));
    int mines_planted = 0;
    while (mines_planted < MINES) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (board[x][y] != -1) {
            board[x][y] = -1;
            mines_planted++;
            
            // Update adjacent counts
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && board[nx][ny] != -1) {
                        board[nx][ny]++;
                    }
                }
            }
        }
    }
}

void print_board(int cursor_x, int cursor_y) {
    printf("\n   ");
    for (int j = 0; j < SIZE; j++) {
        printf("%d ", j);
    }
    printf("\n");
    
    for (int i = 0; i < SIZE; i++) {
        printf("%d |", i);
        for (int j = 0; j < SIZE; j++) {
            // Highlight cursor position
            if (i == cursor_x && j == cursor_y) {
                printf(">");
            } else {
                printf(" ");
            }
            
            if (visible[i][j] == 0) {
                printf("B"); // Hidden
            } else if (visible[i][j] == 2) {
                printf("F"); // Flag (using 'F' because not all terminals support the flag symbol)
            } else {
                if (board[i][j] == -1) {
                    printf("*"); // Mine
                } else if (board[i][j] == 0) {
                    printf(" "); // Empty
                } else {
                    printf("%d", board[i][j]); // Number
                }
            }
        }
        printf("|\n");
    }
    printf("\nControls: WASD to move, SPACE to reveal, F to flag");
}

int main() {
    init_game();
    int cursor_x = 0, cursor_y = 0;
    int game_over = 0;
    int win = 0;
    int total_hidden = SIZE * SIZE - MINES;
    int revealed = 0;
    
    while (!game_over && !win) {
        system("cls"); // Clear screen 
        print_board(cursor_x, cursor_y);
        
        // Check win condition: all non-mine cells revealed
        revealed = 0;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (visible[i][j] == 1) revealed++;
            }
        }
        if (revealed == total_hidden) {
            win = 1;
            break;
        }
        
        // Get input
        char input = getch();
        switch (input) {
            case 'w': case 'W': if (cursor_x > 0) cursor_x--; break;
            case 's': case 'S': if (cursor_x < SIZE-1) cursor_x++; break;
            case 'a': case 'A': if (cursor_y > 0) cursor_y--; break;
            case 'd': case 'D': if (cursor_y < SIZE-1) cursor_y++; break;
            case ' ': 
                if (visible[cursor_x][cursor_y] == 0) {
                    if (board[cursor_x][cursor_y] == -1) {
                        game_over = 1;
                    } else {
                        visible[cursor_x][cursor_y] = 1;
                    }
                }
                break;
            case 'f': case 'F': 
                if (visible[cursor_x][cursor_y] == 0) {
                    visible[cursor_x][cursor_y] = 2; // Flag
                } else if (visible[cursor_x][cursor_y] == 2) {
                    visible[cursor_x][cursor_y] = 0; // Unflag
                }
                break;
        }
    }
    
    system("cls");
    // Reveal the whole board at the end
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == -1) {
                visible[i][j] = 1; // Show mines
            }
        }
    }
    print_board(-1, -1); // Hide cursor
    
    if (game_over) {
        printf("\n\nGAME OVER! You hit a mine at (%d, %d)\n", cursor_x, cursor_y);
    } else if (win) {
        printf("\n\nCONGRATULATIONS! You won!\n");
    }
    
    return 0;
}
