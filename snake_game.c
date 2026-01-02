#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

/* Game field size */
#define WIDTH 20
#define HEIGHT 15
#define MAX_TAIL 100

/* Directions */
#define LEFT 1
#define RIGHT 2
#define UP 3
#define DOWN 4

/* Global game state */
int gameOver;
int x, y;
int fruitX, fruitY;
int score;
int direction;
int tailX[MAX_TAIL], tailY[MAX_TAIL];
int tailLength;

/* Function declarations */
void setup();
void draw();
void input();
void logic();
void clearScreen();
void sleepGame(int ms);

/* Clear console */
void clearScreen() {
    system("cls");
}

/* Delay */
void sleepGame(int ms) {
    Sleep(ms);
}

/* Initialize game */
void setup() {
    gameOver = 0;
    direction = RIGHT;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    srand(time(0));
    fruitX = rand() % (WIDTH - 1);
    fruitY = rand() % (HEIGHT - 1);
    score = 0;
    tailLength = 0;
}

/* Draw game */
void draw() {
    clearScreen();

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0)
                printf("#");

            if (i == y && j == x)
                printf("O");
            else if (i == fruitY && j == fruitX)
                printf("F");
            else {
                int isTail = 0;
                for (int k = 0; k < tailLength; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o");
                        isTail = 1;
                        break;
                    }
                }
                if (!isTail)
                    printf(" ");
            }

            if (j == WIDTH - 1)
                printf("#");
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");

    printf("\nScore: %d\n", score);
    printf("Controls: W A S D | X to quit\n");
}

/* Handle input */
void input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': direction = LEFT; break;
            case 'd': direction = RIGHT; break;
            case 'w': direction = UP; break;
            case 's': direction = DOWN; break;
            case 'x': gameOver = 1; break;
            default: break;
        }
    }
}

/* Game logic */
void logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < tailLength; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (direction) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        gameOver = 1;

    for (int i = 0; i < tailLength; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = 1;
    }

    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % (WIDTH - 1);
        fruitY = rand() % (HEIGHT - 1);
        tailLength++;
    }
}

/* Main function */
int main() {
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
        sleepGame(100);
    }

    clearScreen();
    printf("Game Over!\n");
    printf("Final Score: %d\n", score);

    return 0;
}
