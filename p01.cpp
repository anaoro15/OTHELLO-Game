// Name: aoro
// File: final project

#include <iostream>

const int BOARD_SIZE = 8; // size of the board
const int BLACK = 0;
const int WHITE = 1;
const char BLACK_PIECE = '@';
const char WHITE_PIECE = 'O';


// typedefs
typedef char Board [BOARD_SIZE][BOARD_SIZE];

void print_menu();
void print_message();
void help();
void init(Board board);
void draw(Board board);
void test_draw();
void example_board(Board board);
void toggle_turn(int & turn);
char player_turn(int turn);
char enemy_char(int turn);
void get_move(Board board, char turn, char input[100], int & r, int & c);
void get_valid_positions(int turn, Board board, int valid_row[], int valid_col[], int& valid_len);
void is_valid_position_at_in_EAST_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void is_valid_position_at_in_WEST_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void is_valid_position_at_in_NORTH_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void is_valid_position_at_in_SOUTH_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void is_valid_position_at_in_DIAG1_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void is_valid_position_at_in_DIAG2_direction(int turn, Board board,int row, int col, int valid_row[], int valid_col[], int & valid_len);
void flipEast(Board board, int r, int c, int turn);
void flipWest(Board board, int r, int c, int turn);
void flipNorth(Board board, int r, int c, int turn);
void flipSouth(Board board, int r, int c, int turn);
void flipDiag1(Board board, int r, int c, int turn);
void flipDiag2(Board board, int r, int c, int turn);
void play();


int main()
{    
    // test_draw();
    print_menu();
    print_message();
    
    return 0;
}

//***********************************************************************************
// main while loop for printing the options
//************************************************************************************


void print_message()
{
    char option[1024];
    std::cin >> option;
    while(1)
    {
        switch(option[0])
        {
            case '?':
                help();
                break;
            case 'p':
            case 'P':
                play();
                break;
            case '1':
            case 'L':
                std::cout << "\n*** L/1: TO BE IMPLEMENTED ***\n";
                break;
            case 's':
            case 'S':
                std::cout << "\n*** S/s: TO BE IMPLEMENTED ***\n";
                break;
            case 'q':
            case 'Q':
                 std::cout  << "\nThanks for playing Super Othello Version 0.1" << std::endl;  
                return;
        }
        std::cout << '\n';
        print_menu();
        std::cin >> option;
    }
}

//***********************************************************************************
// printing the menu
//************************************************************************************


void print_menu()
{
    std::cout << "Welcome to Super Othello Version 0.1" << '\n'
              << "by John Doe\n"
              << '\n'
              << "[?]   Help\n"
              << "[P/p] Play a new game\n"
              << "[L/1] Load a previous game\n"
              << "[S/s] Setup te board\n"
              << "[Q/q] Quit\n"
              << "Enter option: ";
}

//***********************************************************************************
// initializing the board
//************************************************************************************


void init(Board board)
 {
    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            board[r][c] = ' ';
            if (r == 3 && c == 3 || r == 4 && c == 4)
            {
                board[r][c] = WHITE_PIECE;
            }
            if (r == 3 && c == 4 || r == 4 && c == 3)
            {
                board[r][c] = BLACK_PIECE;
            }
                
        }
    }
}

//***********************************************************************************
// printing the board
//************************************************************************************


void draw(Board board)
{
    std::cout << '\n' << "  ABCDEFGH\n"
              << " +";
    for (int c = 0; c < BOARD_SIZE; ++c)
    {
        std::cout << "-";
    }
    std::cout << "+\n";
    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        std::cout << r + 1 << '|';
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            std::cout << board[r][c];
        }
        std::cout << '|' << r + 1 << '\n';
    }
    std::cout << " +";
    for (int c = 0; c < BOARD_SIZE; ++c)
    {
        std::cout << "-";
    }
    std::cout << "+\n"
              << "  ABCDEFGH\n"
              << '\n';
}

// void test_draw()
// {
//     char board[N][N];
//     std::cout << "\nTesting draw() function ...\n";
//     init(board);
//     draw(board);
//     std::cout << '\n';
//     board[0][0] = '@';
//     draw(board);
//     std::cout << '\n';
// }

//***********************************************************************************
// example board in help() 
//************************************************************************************

void example_board(Board board)
{
    board[3][3] = 'O';
    board[3][4] = '@';
    board[4][3] = '@';
    board[4][4] = '@';
    board[5][4] = '@';

    std::cout << "  ABCDEFGH\n"
              << " +--------+\n";
    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        std::cout << r + 1 << '|';
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            std::cout << board[r][c];
        }
        std::cout << '|' << r + 1<< '\n';
    }
    std::cout  << " +--------+\n"
               << "  ABCDEFGH\n";
}

//***********************************************************************************
// help function
//************************************************************************************

void help()
{
    Board board;
    std::cout << "\nThe official rules can be found at\n"
              << "http://en.wikipedia.org/wiki/Reversi\n"
              << '\n'
              << "The Othello board is set up in the following manner\n"
              << '\n';

    init(board);
    draw(board);
   

    std::cout << "\nBLACK plays @ and WHITE plays O. Players take turn in entering\n"
              << "moves. The first player to enter a move is BLACK. To place a @\n"
              << "at row 6 and column E, BLACK enters 6E. The result of the move is\n"
              << '\n';

    example_board(board);
   
    std::cout << "\nNote that the WHITE piece at E5 is now a BLACK piece.\n"
              << '\n';
}

//***********************************************************************************
// play function
//************************************************************************************

void toggle_turn(int & turn)
{
    turn = (turn == 0 ? 1 : 0);
}

//***********************************************************************************
// GETTING THE CHAR FOR CURRENT PLAYER
//************************************************************************************

char player_turn(int turn)
{
    char player_turn = (turn == 0 ? BLACK_PIECE : WHITE_PIECE);
    return player_turn;
}

//***********************************************************************************
// GETTING THE OPP CHAR OF THE CURRENT PLAYER
//************************************************************************************

char enemy_char(int turn)
{
    if (player_turn(turn) == BLACK_PIECE)  return WHITE_PIECE;
    else  return BLACK_PIECE;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS
//************************************************************************************

void get_valid_positions(int turn, Board board, int valid_row[], int valid_col[], int & valid_len)
{
    valid_len = 0;
    
        for (int r = 0; r < BOARD_SIZE; ++r)
        {
            for (int c = 0; c < BOARD_SIZE; c++)
            {
                if (board[r][c] == player_turn(turn)) 
                {
                    is_valid_position_at_in_EAST_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    is_valid_position_at_in_WEST_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    is_valid_position_at_in_SOUTH_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    is_valid_position_at_in_NORTH_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    is_valid_position_at_in_DIAG1_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    is_valid_position_at_in_DIAG2_direction (turn, board, r, c, valid_row, valid_col, valid_len);
                    
                }
            }
        }

        // for (int i = 0; i < valid_len; ++i)
        // {
        //     std::cout << "row: " << valid_row[i] << "  Col: " << valid_col[i] << '\n';
        // }
        // std::cout << '\n';
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS GOING EAST
//************************************************************************************

void is_valid_position_at_in_EAST_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    for (int col = c + 1; col < BOARD_SIZE; ++col)
    {
        if (board[r][col] == player_turn(turn)) break;  //if it's player's piece
        else if (board[r][col] == enemy_char(turn))   //if it's enemy piece
        {
            ++count;
            continue;
        }
        else if (board[r][col] == ' ')    // if it's space
        {
            if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
            {
                valid_row[valid_len] = r;     // stores those row and colums as valid spaces
                valid_col[valid_len] = col;
                ++valid_len;
            }
            break;
        }
    }
    return;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS GOING WEST
//************************************************************************************

void is_valid_position_at_in_WEST_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    for (int col = c - 1; col > -1; --col)
    {
        if (board[r][col] == player_turn(turn)) break;  //if it's player's piece
        else if (board[r][col] == enemy_char(turn))   //if it's enemy piece
        {
            ++count;
            continue;
        }
        else if (board[r][col] == ' ')    // if it's space
        {
            if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
            {
                valid_row[valid_len] = r;     // stores those row and colums as valid spaces
                valid_col[valid_len] = col;
                ++valid_len;
            }
            break;
        }
    }
    return;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS GOING NOTH
//************************************************************************************

void is_valid_position_at_in_NORTH_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    for (int row = r - 1; row > -1; --row)
    {
        if (board[row][c] == player_turn(turn)) break;  //if it's player's piece
        else if (board[row][c] == enemy_char(turn))   //if it's enemy piece
        {
            ++count;
            continue;
        }
        else if (board[row][c] == ' ')    // if it's space
        {
            if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
            {
                valid_row[valid_len] = row;     // stores those row and colums as valid spaces
                valid_col[valid_len] = c;
                ++valid_len;
            }
            break;
        }
    }
    return;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS GOING SOUTH
//************************************************************************************

void is_valid_position_at_in_SOUTH_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    for (int row = r + 1;  row < BOARD_SIZE; ++row)
    {
        if (board[row][c] == player_turn(turn)) break;  //if it's player's piece
        else if (board[row][c] == enemy_char(turn))   //if it's enemy piece
        {
            ++count;
            continue;
        }
        else if (board[row][c] == ' ')    // if it's space
        {
            if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
            {
                valid_row[valid_len] = row;     // stores those row and colums as valid spaces
                valid_col[valid_len] = c;
                ++valid_len;
            }
            break;
        }
    }
    return;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS TOP LEFT- BOTTOM rIGHT DIAGONAL
//************************************************************************************

void is_valid_position_at_in_DIAG1_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    if (r == c)
    {
        for (int i = 0; i < BOARD_SIZE; ++i)
        {
            if (board[i][i] == player_turn(turn)) break;  //if it's player's piece
            else if (board[i][i] == enemy_char(turn))   //if it's enemy piece
            {
                ++count;
                continue;
            }
            else if (board[i][i] == ' ')    // if it's space
            {
                if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
                {
                    valid_row[valid_len] = i;     // stores those row and colums as valid spaces
                    valid_col[valid_len] = i;
                    ++valid_len;
                }
                break;
            }
        }
    }
    return;
}

//***********************************************************************************
// CHECKING FOR ALL VALID POSITIONS TOP BOTTOM rIGHT - BOTTOM LEFT DIAGONAL
//************************************************************************************

void is_valid_position_at_in_DIAG2_direction(int turn, Board board, int r, int c, int valid_row[], int valid_col[], int & valid_len)
{
    int count = 0;
    if (r + c == BOARD_SIZE -1)
    {
        for (int i = 0; i < BOARD_SIZE; ++i)
        {
            if (board[i][BOARD_SIZE - 1 - i] == player_turn(turn)) break;  //if it's player's piece
            else if (board[i][i] == enemy_char(turn))   //if it's enemy piece
            {
                ++count;
                continue;
            }
            else if (board[i][BOARD_SIZE - i - 1] == ' ')    // if it's space
            {
                if (count > 0)                  // checks if there was any enemy pieces found on the way to the space
                {
                    valid_row[valid_len] = i;     // stores those row and colums as valid spaces
                    valid_col[valid_len] = BOARD_SIZE - i - 1;
                    ++valid_len;
                }
                break;
            }
        }
    }
    return;
}

//***********************************************************************************
// FLIPPING THE CHARS WHEN GOING EAST
//************************************************************************************

void flipEast(Board board, int r, int c, int turn)
{
    bool flip = 0;
    int count = 0;
    for (int col = c + 1; col < BOARD_SIZE; ++col)
    {
        if (board[r][col] == enemy_char(turn))
        {
            ++count;
        }
        else if (board[r][col] == player_turn(turn))
        {
            if (count > 0) flip = 1;
            break;
        }
        else break;
    }
    if (flip)
    {
        for (int col = c + 1; col < BOARD_SIZE; ++col)
        {
            if (board[r][col] == enemy_char(turn)) board[r][col] == player_turn(turn);
            else if (board[r][col] == player_turn(turn)) break;
        }
    }
    return;
}

//***********************************************************************************
// FLIPPING THE CHARS WHEN GOING WEST
//************************************************************************************

void flipWest(Board board, int r, int c, int turn)
{
    bool flip = 0;
    int count = 0;
    for (int col = c - 1; col > -1; --col)
    {
        if (board[r][col] == enemy_char(turn))
        {
            ++count;
        }
        else if (board[r][col] == player_turn(turn))
        {
            if (count > 0) flip = 1;
            break;
        }
        else break;
    }
    if (flip)
    {
        for (int col = c - 1; col > -1; --col)
        {
            if (board[r][col] == enemy_char(turn)) board[r][col] == player_turn(turn);
            else if (board[r][col] == player_turn(turn)) break;
        }
    }
    return;
}
//***********************************************************************************
// GETTING THE MOVE FROM THE USER
//************************************************************************************

void get_move(Board board, int turn, char input[100], int & r, int & c, int valid_row[], int valid_col[], int & valid_len)
{
    
    while (1)
    {
        std::cout << (turn == 0 ? "BlACK'S turn: " : "WHITE'S turn: ");

        std::cin >> input;
        
        c = input[0] - int('A');
        r = input[1] - int('1');

            
        if (input[0] == 'q' && input[1] == '\0')
        {
            return;
        }
        
        for (int i = 0; i < valid_len; ++i)
        {
            if (r == valid_row[i] && c == valid_col[i])
            {
                board[r][c] = player_turn(turn);
                flipEast(board, r,  c, turn);
                flipWest(board, r,  c, turn);
                return;
            }
        }
        
        std::cout << "Invalid position\n";
    }
}

//***********************************************************************************
// MAIN WHILE LOOP IN PLAY
//************************************************************************************

void play()
{
    Board board;
    int turn = 0;
    char input[100];
    int valid_row[BOARD_SIZE];
    int valid_col[BOARD_SIZE];
    int valid_len;
    
    init(board);

    while(1)
    {
        
        get_valid_positions(turn, board, valid_row, valid_col, valid_len);
    
        if (valid_len > 0)
        {
        
        
            draw(board);
            int r, c;
            bool valid_move = false;
        
            get_move(board, turn, input, r, c, valid_row, valid_col, valid_len);


            if (input[0] == 'q' && input[1] == '\0')
            {
                return;
            }
                    
            toggle_turn(turn);
            
        }
        if (valid_len == 0)
        {
            std::cout << "Game over!!" << std::endl;

            break;
        }
    }
    }
    

//***********************************************************************************
//************************************************************************************
