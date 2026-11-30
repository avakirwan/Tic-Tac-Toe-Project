// ui.c - user interface (Member 3)
// This file draws every screen in the game window using raylib.
// Each screen is a loop that keeps drawing until the player clicks something.
//Summary ^

#include <stdlib.h>
#include <string.h>
#include "raylib.h"
#include "ui.h"

//Sizes:
#define window_width 1200//width of window
#define window_height 950//height
#define button_width 560//buttons width
#define button_height 66//button height
#define button_gap 22//gap between menu buttons
#define board_size_pixels 640//board width and height
#define board_left ((window_width - board_size_pixels) / 2)//left edge of board (centred)
#define board_top 160//top edge of board
#define max_message_length 80//longest message that can store

//Colours:
#define main_colour MAROON//colour of the title bar and headings
#define x_colour RED//colour of X
#define o_colour BLUE//colour of O

char status_message[max_message_length] = "";

//closes the game if the window's x button is clicked
void check_close()
{
    if (WindowShouldClose()) {//was the x button clicked
        CloseWindow();//close window
        exit(0);//end
    }
}

//text in the middle of the window (left to right)
void draw_centered(const char text[], int y_position, int font_size, Color colour)
{
    int width = MeasureText(text, font_size);
    DrawText(text, (window_width - width) / 2, y_position, font_size, colour);
}

//draws the coloured bar at the top of the screen with a title
void draw_title(const char title[])
{
    DrawRectangle(0, 0, window_width, 90, main_colour);//bar across the top
    draw_centered(title, 26, 40, RAYWHITE);//white title text on the bar
}

//draws a button and returns 1 if it was clicked. otherwise 0
int button(Rectangle rectangle, const char text[])
{
    Vector2 mouse_position  = GetMousePosition();//mouse position
    int     mouse_on_button = CheckCollisionPointRec(mouse_position, rectangle);//1 if mouse is on the button
    int     text_width  = MeasureText(text, 28);//width of the button text

    DrawRectangleRounded(rectangle, 0.3f, 8, LIGHTGRAY);//grey button
    DrawRectangleRoundedLines(rectangle, 0.3f, 8, DARKGRAY);

    DrawText(text, (int)(rectangle.x + (rectangle.width - text_width) / 2),//text centred across
                   (int)(rectangle.y + (rectangle.height - 28) / 2), 28, DARKGRAY);

    return mouse_on_button && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);//clicked on the button
}

//draws a button at the bottom of the screen(eg start)
int bottom_button(const char text[])
{
    Rectangle rectangle;
    rectangle.x      = (window_width - 240) / 2.0f;
    rectangle.y      = window_height - 90;
    rectangle.width  = 240;
    rectangle.height = 56;
    return button(rectangle, text);
}

//gives back red for x and blue for o
Color mark_colour(char mark)
{
    return (mark == 'X') ? x_colour : o_colour;//if x then red, else blue
}

//works out where one board square is on the screen
Rectangle square_rectangle(const Board *board, int row, int column)
{
    float     square_size = (float)board_size_pixels / board->size;//size of one square
    Rectangle rectangle;//the squares rectangle
    rectangle.x      = board_left + column * square_size;//left edge
    rectangle.y      = board_top + row * square_size;//top edge
    rectangle.width  = square_size;
    rectangle.height = square_size;
    return rectangle;
}

//draws the whole board
void draw_board(const Board *board)
{
    int   position, row, column;//square number, row and column
    int   number_of_squares = board->size * board->size;//9 squares (3x3) or 16 (4x4)
    char  mark;//what is in the square
    int   mark_font_size   = (board->size == 3) ? 140 : 106;//size of x and o
    int   number_font_size = 26;//size of the square numbers

    for (position = 1; position <= number_of_squares; position++) {//go through every square
        board_pos_to_rc(board, position, &row, &column);//turn the number into row and column
        Rectangle rectangle = square_rectangle(board, row, column);//where the square is on screen
        mark = board->cells[row][column];//'x', 'o' or empty

        DrawRectangleRec(rectangle, WHITE);
        DrawRectangleLinesEx(rectangle, 3, DARKGRAY);

        if (mark == EMPTY_CELL) {//square empty
            const char *number_text = TextFormat("%d", position);//number as text
            DrawText(number_text, (int)(rectangle.x + 8), (int)(rectangle.y + 6), number_font_size, GRAY);//small number in corner
        } else {//square has x or o
            char text[2] = { mark, '\0' };//turn the mark into string
            int  mark_width = MeasureText(text, mark_font_size);
            DrawText(text, (int)(rectangle.x + (rectangle.width - mark_width) / 2),//draw it in the middle of square
                           (int)(rectangle.y + (rectangle.height - mark_font_size) / 2),
                           mark_font_size, mark_colour(mark));//red or blue
        }
    }
}

//shows a list of buttons and returns 1 for the 1st, 2 for the 2nd, etc.
int menu_screen(const char title[], char options[][30], int count)
{
    int i;//loop counter
    int clicked = 0;//0 means nothing clicked
    float first_button_top = 140;//y position of the first button
    Rectangle rectangle;//rectangle for each button

    while (clicked == 0) {//keep going until a button is clicked
        check_close();
        BeginDrawing();
        ClearBackground(RAYWHITE);//wipe screen
        draw_title(title);

        for (i = 0; i < count; i++) {//each button
            rectangle.x      = (window_width - button_width) / 2.0f;//left edge (centred)
            rectangle.y      = first_button_top + i * (button_height + button_gap);//each button lower than the last
            rectangle.width  = button_width;
            rectangle.height = button_height;
            if (button(rectangle, options[i])) {//was this button clicked
                clicked = i + 1;//remember which one (counting from 1)
            }
        }
        EndDrawing();//show the frame on screen
    }
    return clicked;//give back the button number
}

//opens the game window
void ui_init()
{
    InitWindow(window_width, window_height, "Tic Tac Toe");//make the window
    SetTargetFPS(60);//redraw 60 times a second
}

//closes
void ui_close()
{
    CloseWindow();
}

//main menu. returns 1 to 4
int ui_main_menu()
{
    char options[4][30] = { "Play a single game", "Tournament",//button names
                            "How to play", "Quit" };
    strcpy(status_message, "");//clear old messages
    return menu_screen("TIC  TAC  TOE", options, 4);//show the menu
}

//board size. returns 3 or 4
int ui_ask_board_size()
{
    char options[2][30] = { "3 x 3  (3 in a row)", "4 x 4  (4 in a row)" };
    int choice = menu_screen("Board size", options, 2);
    return (choice == 1) ? MIN_SIZE : MAX_SIZE;//turn into 3 or 4
}

//game mode. returns 1 (vs player) or 2 (vs computer)
int ui_ask_game_mode()
{
    char options[2][30] = { "Player vs Player", "Player vs Computer" };//button names
    return menu_screen("Game mode", options, 2);//show and return choice
}

//difficulty. returns 1 (easy), 2 (medium) or 3 (tough)
int ui_ask_difficulty()
{
    char options[3][30] = { "Easy  (random)", "Medium  (blocks you)",
                            "Tough  (Minimax)" };
    return menu_screen("Computer difficulty", options, 3);
}

//asks how long the tournament is - returns 3, 5 or 7
int ui_ask_series_length()
{
    char options[3][30] = { "Best of 3", "Best of 5", "Best of 7" };
    int choice = menu_screen("Tournament length", options, 3);//1, 2 or 3

    switch (choice) {//turn the button number into games
        case 1:  return 3;//button 1 = best of 3
        case 2:  return 5;
        default: return 7;
    }
}

//player type a name (letters, numbers and spaces only, max 20)
void ui_read_name(const char title[], char name[], const char default_name[])
{
    char text[max_name_length] = "";//what has been typed so far
    char warning[max_message_length] = "";//red warning message (empty = none)
    int  name_length = 0;//how many characters typed
    int  finished_typing = 0;//becomes 1 when enter or OK is pressed
    int  key;//the key that was typed
    Rectangle name_box;//the typing box
    Rectangle ok_button;//OK button

    name_box.x = (window_width - 500) / 2.0f;//typing box: left edge (centred)
    name_box.y = 220;//top edge
    name_box.width  = 500;
    name_box.height = 60;

    ok_button.x = (window_width - 240) / 2.0f;//OK button:
    ok_button.y = 340;//top edge
    ok_button.width  = 240;
    ok_button.height = 56;

    while (finished_typing == 0) {
        check_close();

        key = GetCharPressed();//get the next key typed (0 if none)
        while (key > 0) {//go through every key typed
            if ((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z') ||//a letter
                (key >= '0' && key <= '9') || key == ' ') {//or number or space
                if (name_length < max_name_length - 1) {//still room in the name?
                    text[name_length] = (char)key;//add the character
                    name_length++;//1 more character
                    text[name_length] = '\0';//end the string
                    strcpy(warning, "");//clear any warning
                } else {//name is full
                    strcpy(warning, "Names can be 20 characters at most.");
                }
            } else { //not allowed (eg. symbol)
                strcpy(warning, "Letters, numbers and spaces only.");
            }
            key = GetCharPressed();//get the next key
        }

        if (IsKeyPressed(KEY_BACKSPACE) && name_length > 0) {//backspace pressed
            name_length--;//one less character
            text[name_length] = '\0';//remove the last one
        }
        if (IsKeyPressed(KEY_ENTER)) {//enter pressed
            finished_typing = 1;//finished typing
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);//wipe the screen
        draw_title(title);//title bar
        draw_centered("Type a name, then press Enter or OK", 160, 22, DARKGRAY);//instructions

        DrawRectangleRec(name_box, WHITE);//white typing box
        DrawRectangleLinesEx(name_box, 3, main_colour);//border around it
        DrawText(text, (int)name_box.x + 14, (int)name_box.y + 16, 30, BLACK);//the typed name
        DrawText("_", (int)name_box.x + 16 + MeasureText(text, 30), (int)name_box.y + 16,//cursor after
                 30, main_colour);//name

        draw_centered(TextFormat("Leave empty to use \"%s\"", default_name),// leave empty to use 'player 1' as name
                      295, 20, GRAY);
        draw_centered(warning, 420, 22, RED);//warning (if there is one)

        if (button(ok_button, "OK")) {
            finished_typing = 1;
        }
        EndDrawing();//show the frame
    }

    if (name_length == 0) {//nothing was typed
        strcpy(name, default_name);//use the default name
    } else {
        strcpy(name, text);//use the typed name
    }
}

//screen before each tournament game: shows game number and who is x and o
void ui_show_game_header(int game_number, int series_length,
                         const Player *first_player, const Player *second_player)
{
    while (1) {//repeat until start is clicked
        check_close();
        BeginDrawing();
        ClearBackground(RAYWHITE);//wipe the screen
        draw_title(TextFormat("Game %d of %d", game_number, series_length));//e.g. game 1 of 3
        draw_centered(TextFormat("X:  %s", first_player->name),  200, 34, x_colour);//who is X
        draw_centered(TextFormat("O:  %s", second_player->name), 260, 34, o_colour);//who is O
        draw_centered("X goes first", 340, 24, DARKGRAY);//reminder
        if (bottom_button("Start")) {//start clicked
            EndDrawing();
            return;
        }
        EndDrawing();//show the frame
    }
}

//shows the board and waits for the player to click a square
//returns the number of the square clicked
int ui_ask_move(const Board *board, const Player *player)
{
    int position, row, column;//square number, row and column
    int number_of_squares  = board->size * board->size;//9 or 16 squares
    int chosen_square = 0;//0 means no square clicked
    Vector2 mouse_position;//mouse position

    while (chosen_square == 0) {//keep going until a square is clicked
        check_close();
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_title("Tic Tac Toe");
        draw_centered(TextFormat("%s (%c) - click a cell", player->name, player->mark),//whos turn
                      105, 26, mark_colour(player->mark));
        draw_board(board);
        draw_centered(status_message, board_top + board_size_pixels + 20, 22, MAROON);//message under board

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            mouse_position = GetMousePosition();//where was mouse clicked
            for (position = 1; position <= number_of_squares; position++) {//check every square
                board_pos_to_rc(board, position, &row, &column);//square number to row and column
                if (CheckCollisionPointRec(mouse_position, square_rectangle(board, row, column))) {
                    chosen_square = position;//this is the chosen square
                }
            }
        }
        EndDrawing();
    }

    strcpy(status_message, "");//clear the old message
    return chosen_square;//give back the square number
}

//sets the message when a move is not allowed
void ui_show_move_error(MoveResult result)
{
    if (result == MOVE_OCCUPIED) {//square already used
        strcpy(status_message, "That cell is already taken - pick another.");
    } else if (result == MOVE_OUT_OF_RANGE) {//square not on the board
        strcpy(status_message, "That cell isn't on the board.");
    }
}

//shows the final board and who won (winner is NULL for a draw)
void ui_show_game_result(const Board *board, GameStatus status, const Player *winner)
{
    strcpy(status_message, "");//clear old messages

    while (1) {//repeat until continue is clicked
        check_close();
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_title("Tic Tac Toe");

        if (status == GAME_WIN && winner != NULL) {//someone won
            draw_centered(TextFormat("%s (%c) wins!", winner->name, winner->mark),//winner text
                          100, 34, mark_colour(winner->mark));//in colour blue or red
        } else {//noone won
            draw_centered("It's a draw!", 100, 34, DARKGRAY);
        }
        draw_board(board);//show the final board

        if (bottom_button("Continue")) {//continue clicked
            EndDrawing();//finish the frame
            return;//leave this screen
        }
        EndDrawing();
    }
}

//shows the tournament scores
void ui_show_scoreboard(const Player *player1, const Player *player2,
                        int draws, int games_played, int series_length)
{
    Rectangle score_card;//white box behind scores
    int name_left, score_left;//x positions for names and scores

    score_card.x = (window_width - 560) / 2.0f;//left edge (centred)
    score_card.y = 190;//top edge
    score_card.width  = 560;//width
    score_card.height = 230;//height

    name_left  = (int)score_card.x + 30;//x position for names
    score_left = (int)(score_card.x + score_card.width) - 60;//x position for scores

    while (1) {//repeat until Continue is clicked
        check_close();//stop if the window was closed
        BeginDrawing();//start drawing
        ClearBackground(RAYWHITE);//wipe the screen
        draw_title("Scoreboard");//title bar

        draw_centered(TextFormat("Games played: %d of %d", games_played, series_length),//games so far
                      130, 26, DARKGRAY);

        DrawRectangleRounded(score_card, 0.1f, 8, WHITE);
        DrawRectangleRoundedLines(score_card, 0.1f, 8, DARKGRAY);

        DrawText(player1->name, name_left, 220, 30, BLACK);//player 1 name
        DrawText(TextFormat("%d", player1->wins), score_left, 220, 30, BLACK);//player 1 wins
        DrawText(player2->name, name_left, 290, 30, BLACK);//player 2 name
        DrawText(TextFormat("%d", player2->wins), score_left, 290, 30, BLACK);//player 2 wins
        DrawText("Draws", name_left, 360, 30, GRAY);//draws label
        DrawText(TextFormat("%d", draws), score_left, 360, 30, GRAY);//no. of draws

        if (bottom_button("Continue")) {//continue clicked
            EndDrawing();//finish the frame
            return;//leave this screen
        }
        EndDrawing();//show the frame
    }
}

//shows who won the tournament (winner is NULL for a draw)
void ui_show_tournament_winner(const Player *winner)
{
    while (1) {//repeat until the button is clicked
        check_close();//stop if the window was closed
        BeginDrawing();//start drawing
        ClearBackground(RAYWHITE);//wipe the screen
        draw_title("Tournament over");//title bar

        if (winner != NULL) {//there is a winner
            draw_centered(winner->name, 230, 48, GOLD);//winner's name
            draw_centered("wins the tournament!", 300, 34, DARKGRAY);
        } else {//scores were level
            draw_centered("It's a draw!", 260, 48, DARKGRAY);
        }

        if (bottom_button("Main menu")) {//button clicked
            EndDrawing();//finish the frame
            return;//go back to the menu
        }
        EndDrawing();//show the frame
    }
}

//shows the "how to play" screen
void ui_show_tutorial()
{
    char lines[17][50] = {//each line of text on the screen
        "GOAL",
        "Fill a whole row, column or diagonal",
        "with your mark (X or O).",
        "3 x 3 board: 3 in a line.  4 x 4: 4 in a line.",
        "",
        "YOUR TURN",
        "Click any empty square. X always goes first.",
        "Taken squares can't be used - just pick again.",
        "",
        "MODES",
        "Player vs Player: take turns with the mouse.",
        "Player vs Computer: Easy, Medium or Tough.",
        "",
        "TOURNAMENT  (best of 3, 5 or 7)",
        "Win = 1 point, draw = 0. Players swap who is X.",
        "Ends early once the leader can't be caught.",
        "Most wins takes it; level = tournament draw."
    };
    int count = sizeof(lines) / sizeof(lines[0]);//how many lines there are
    int i;
    int text_left = (window_width - 560) / 2;//x position of the text

    while (1) {//repeat until back is clicked
        check_close();//stop if the window was closed
        BeginDrawing();
        ClearBackground(RAYWHITE);//wipe screen
        draw_title("How to play");

        for (i = 0; i < count; i++) {//draw each line
            if (i == 0 || i == 5 || i == 9 || i == 13) {//heading lines
                DrawText(lines[i], text_left, 120 + i * 34, 26, main_colour);//bigger in red
            } else {//normal lines
                DrawText(lines[i], text_left, 120 + i * 34, 22, DARKGRAY);//smaller in grey
            }
        }

        if (bottom_button("Back")) {//if back clicked
            EndDrawing();//finish the frame
            return;//back to the menu
        }
        EndDrawing();
    }
}
