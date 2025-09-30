#include <stdio.h>
#include <string.h>
#include "ansi-colors.h"

// Board Values
#define BOARD_SIZE 5

#define EMPTY 0
#define PLAYER_1 1
#define PLAYER_2 2

// Board Index Names
#define TOP_LEFT 0
#define TOP_RIGHT 1
#define MIDDLE 2
#define BOTTOM_LEFT 3
#define BOTTOM_RIGHT 4

#define TRUE 1
#define FALSE 0

#define REDO "\e[1;31mO"
#define BLUEO "\e[1;34mO"

/*  Defines a 2D array that keeps track of which nodes are adjacent.
    isAdjacent[NODE_NAME_1][NODE_NAME_2] tells us if NODE_NAME_1 is adjacent to NODE_NAME_2
    This matrix is symmetrical if that matters (using up my MATH33 knowledge LOL)
    0 means not adjacent, 1 means adjacent
*/
const int isAdjacent[BOARD_SIZE][BOARD_SIZE] = 
{
    // isAdjacent[TOP_LEFT][...]
    { FALSE, FALSE, TRUE, TRUE, FALSE },
    // isAdjacent[TOP_RIGHT][...]
    { FALSE, FALSE, TRUE, FALSE, TRUE },
    // isAdjacent[MIDDLE][...]
    { TRUE, TRUE, FALSE, TRUE, TRUE },
    // isAdjacent[BOTTOM_LEFT][...]
    { TRUE, FALSE, TRUE, FALSE, TRUE },
    // isAdjacent[BOTTOM_RIGHT][...]
    { FALSE, TRUE, TRUE, TRUE, FALSE }
};



void gameStart(int board[]);
void printBoard(int board[]);
void getPossibleMoves(int board[], int player, int possibleMoves[]);
void printPossibleMoves(int boardPosition, int player);
void printRules();
void clearInputBuffer();


int main()
{
    printRules();
    int board[BOARD_SIZE];
    gameStart(board);
    int gameOver = 0;
    int currentPlayer = PLAYER_1;
    int possibleMoves[2];
    int emptyPosition = MIDDLE;
    do 
    {
        printBoard(board);
        getPossibleMoves(board, currentPlayer, possibleMoves);
        if (possibleMoves[0] == -1)
        {
            gameOver = TRUE;
        }
        else
        {
            // List Possible Moves
            int totalMoves = 0;
            char color[8];
            if (currentPlayer == PLAYER_1)
            {
                strcpy(color, BBLU);
            }
            else if (currentPlayer == PLAYER_2)
            {
                strcpy(color, BRED);
            }
            printf("It is %sPlayer %d's %sTurn.\n", color, currentPlayer, CRESET);
            for (int i = 0; i < 2; i++) 
            {
                if (possibleMoves[i] != -1)
                {
                    totalMoves = i + 1;
                    printf("[%d] ", i + 1);
                    printPossibleMoves(possibleMoves[i], currentPlayer);
                }
            }
            if (totalMoves == 0)
            {
                gameOver = TRUE;
            }
            else 
            {
                // Prompt user for input
                int done = FALSE;
                do
                {
                    int move = -1;
                    printf("Enter a move to make: ");
                    if (scanf("%d", &move) != 1) 
                    {
                        printf("That is not a valid move.\n");
                        clearInputBuffer();
                    }
                    else if ((move <= 0 ) || move > totalMoves) 
                    {
                        printf("That is not a valid move.\n");
                    }
                    else 
                    {
                        // Make the move
                        board[possibleMoves[move - 1]] = EMPTY;
                        board[emptyPosition] = currentPlayer;
                        // Update the Empty position
                        emptyPosition = possibleMoves[move - 1];
                        if (currentPlayer == PLAYER_1)
                        {
                            currentPlayer = PLAYER_2;
                        }
                        else if (currentPlayer == PLAYER_2)
                        {
                            currentPlayer = PLAYER_1;
                        }
                        done = TRUE;
                    }
                } while (!done);
            }
        }
    } while(!gameOver);
    printf("%sGame Over!%s\n", BWHT, CRESET);
    char color[8];
    if (currentPlayer == PLAYER_1)
    {
        strcpy(color, BBLU);
    }
    else if (currentPlayer == PLAYER_2)
    {
        strcpy(color, BRED);
    }
    printf("%sPlayer %d lost%s!\n", color, currentPlayer, CRESET);
    return 0;
}

void gameStart(int board[])
{
    board[TOP_LEFT] = PLAYER_2;
    board[TOP_RIGHT] = PLAYER_2;
    board[MIDDLE] = EMPTY;
    board[BOTTOM_LEFT] = PLAYER_1;
    board[BOTTOM_RIGHT] = PLAYER_1;
}

void getPossibleMoves(int board[], int player, int possibleMoves[]) 
{
    int current = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        // Check if the Board position has the player's piece
        if (board[i] == player) 
        {
            for (int j = 0; j < BOARD_SIZE; j++) 
            {
                if (board[j] == EMPTY && isAdjacent[i][j] == TRUE)
                {
                    // Save the move because it is possible
                    possibleMoves[current] = i;
                    current++;
                }
            }
        }
    }
    // Fill remaining values with -1 (meaning no possible move)
    for (int i = current; i < 2; i++)
    {
        possibleMoves[i] = -1;
    }
}

void printBoard(int board[])
{
    char boardString[BOARD_SIZE][20];
    for (int i = 0; i < BOARD_SIZE; i++) 
    {
        if (board[i] == PLAYER_1)
        {
            strcpy(boardString[i], BLUEO);
        }
        else if (board[i] == PLAYER_2)
        {
            strcpy(boardString[i], REDO);
        }
        else
        {
            strcpy(boardString[i], "x");
        }
    }
    printf("%s%s     %s%s\n", boardString[TOP_LEFT], CRESET, boardString[TOP_RIGHT], CRESET);
    printf("|\\   /|\n");
    printf("|  %s%s  |\n", boardString[MIDDLE], CRESET);
    printf("|/   \\|\n");
    printf("%s%s-----%s%s\n", boardString[BOTTOM_LEFT], CRESET, boardString[BOTTOM_RIGHT], CRESET);
}

void printRules()
{
    printf("%sHello! Welcome to Pong Hau K'i!%s\n", BWHT, CRESET);
    printf("The board consists of five nodes. Four of them are arranged as the corners of the square and one node is in the middle.\n");
    printf("The middle node is connected diagonally to each corner. Each corner is connected to the two adjacent corners and also to the center node.\n");
    printf("The only exception is that the top left and top right corner nodes are not connected to each other.\n");
    printf("%sThe first player%s plays with two blue pieces and %sthe second player%s plays with two red pieces.\n", BLU, CRESET, RED, CRESET);
    printf("Move any one of your pieces to an adjacent unoccupied node. You win if your opponent cannot move either of their pieces on their turn.\n");
    printf("Good Luck!\n");
}

void printPossibleMoves(int boardPosition, int player)
{
    char color[8];
    char positionString[20];
    if (player == PLAYER_1) 
    {
        strcpy(color, BLU);
    }
    else if (player == PLAYER_2)
    {
        strcpy(color, RED);
    }
    switch (boardPosition)
    {
        case TOP_LEFT: 
            strcpy(positionString, "top-left");
            break;
        case TOP_RIGHT:
            strcpy(positionString, "top-right");
            break;
        case MIDDLE:
            strcpy(positionString, "middle");
            break;
        case BOTTOM_LEFT:
            strcpy(positionString, "bottom-left");
            break;
        case BOTTOM_RIGHT:
            strcpy(positionString, "bottom-right");
            break;
    }
    printf("You can move the %s%s piece%s.\n", color, positionString, CRESET);
}

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}