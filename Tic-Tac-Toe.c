#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BOARD_SIZE 3
#define X 'X'
#define O 'O'

typedef struct
{
    int player;
    int computer;
    int draw;
} score;

int difficulty;
score scores = {.player = 0, .computer = 0, .draw = 0};

void input_difficulty();
void clear_screen();
void print_board(char board[BOARD_SIZE][BOARD_SIZE], score scores);
int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player);
int check_draw(char board[BOARD_SIZE][BOARD_SIZE]);
void play_game();
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col);
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);

void input_difficulty()
{
    while (1)

    {
        printf("select difficulty level: \n");
        printf("1. easy \n");
        printf("2. impossible \n");
        printf("enter your choice: ");
        scanf("%d", &difficulty);

        if (difficulty != 1 && difficulty != 2)
        {
            printf("invalid choice enter (1/2)\n");
        }
        else
        {
            break;
        }
    }
}

void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE], score scores)
{
    clear_screen();
    printf("Score - Player X: %d, Computer O: %d, Draw: %d \n", scores.player, scores.computer, scores.draw);
    printf("Tic Tac Toe\n");

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        printf("\n");
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf(" %c ", board[i][j]);
            if (j < BOARD_SIZE - 1)
            {
                printf("|");
            }
        }
        if (i < BOARD_SIZE - 1)
        {
            printf("\n---+---+---");
        }
    }

    printf("\n\n");
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
        {
            return 1;
        }

        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return 1;
    }

    return 0;
}

int check_draw(char board[BOARD_SIZE][BOARD_SIZE])
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == ' ')
            {
                return 0;
            }
        }
    }
    return 1;
}

void play_game()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
    char current_player = rand() % 2 == 0 ? X : O;
    int row, col;

    print_board(board, scores);
    while (1)
    {
        printf("Player %c's turn\n", current_player);

        if (current_player == X)
        {
            player_move(board);
            if (check_win(board, X))
            {
                scores.player++;
                print_board(board, scores);
                printf("\nPlayer X wins!\n");
                break;
            }
            current_player = O;
        }
        else
        {
            computer_move(board);
            print_board(board, scores);
            if (check_win(board, O))
            {
                scores.computer++;
                print_board(board, scores);
                printf("\nI win! Well played !\n");
                break;
            }
            current_player = X;
        }
        print_board(board, scores);
        if (check_draw(board))
        {
            scores.draw++;
            print_board(board, scores);
            printf("\nIts a draw\n");
            break;
        }
    }
}

int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int col)
{
    return !((row < 1 || row > 3) ||
             (col < 1 || col > 3) ||
             board[row - 1][col - 1] != ' ');
}
void player_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    int count = 0,x,y;
    for (int i = 0; i < BOARD_SIZE; i++)
    {   
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == ' ')
            {
                count++;
                x = i;
                y = j;
            }
            
        }
        
    }

    if (count == 1){
        board[x][y] = X;
        return;
    }

    int row, col;
    do
    {
        printf("Player X's");
        printf("Enter row and column (1-3) for X's move : ");
        scanf("%d %d", &row, &col);
    } while (is_valid_move(board, row, col) == 0);
    row--;
    col--;
    board[row][col] = X;
}

void computer_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    int row, col;
    // play for immediate move
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = O;
                if (check_win(board, O))
                {
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    // block player's move
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = X;
                if (check_win(board, X))
                {
                    board[i][j] = O;
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }
    
    //Immposible mode
    if (difficulty == 2)
    {
        //play center
       if (board[1][1] == ' ')
        {
            board[1][1] = O;
            return;
        }
        

        //play corner
        int corners[4][2] = {{0, 0}, {0, 2}, {2, 0}, {2, 2}};
        for (int i = 0; i < 4; i++)
        {
            if (board[corners[i][0]][corners[i][1]] == ' ')
            {
                board[corners[i][0]][corners[i][1]] = O;
                return;
            }
        }
    }
    

    // playe First available move
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = O;

                return;
            }
        }
    }
}

int main()
{
    srand(time(NULL));
    int choice;
    input_difficulty();
    do
    {
        play_game();
        printf("Play again? (1 for yes, 0 for no): ");
        scanf("%d", &choice);
        if (choice != 1 && choice != 0)
        {
            printf("Invalid choice. Please enter 1 or 0.\n");
        }
    } while (choice == 1);
    printf("Thanks for playing!");
    return 0;
}
