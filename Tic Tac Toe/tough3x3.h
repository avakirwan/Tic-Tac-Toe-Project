#ifndef TOUGH3X3_H
#define TOUGH3X3_H

// variables
extern char num[10];
extern char computer_symbol;
extern char player_symbol;

//functions
int moves_left(void);
int evaluate(void);
int minimax(int depth, int turn);
int tough(void);

#endif // TOUGH3X3_H
