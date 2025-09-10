#include <stdio.h>

char game_board[3][3] = {
  {'-', '-', '-'},
  {'-', '-', '-'},
  {'-', '-', '-'}
};

struct Player {
  char name[30];
  char sign;
}player1, player2;

struct Player* currentPlayer;

void print_game_board() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (j == 2) {
        printf(" %c ", game_board[i][j]);
      }
      else {
        printf(" %c |", game_board[i][j]);
      }
    }
    if (i == 2) {
      printf("\n\n");
    }
    else {
      printf("\n___________\n");
    }
  }
}

void switch_player_turn() {
  if (currentPlayer == &player1) currentPlayer = &player2;
  else currentPlayer = &player1;
}
int check_win_or_lose() {
  int hasWon = 0;

  //horizontal
  for (int i = 0; i < 3; i++) {
    if (game_board[i][0] != '-' || game_board[i][1] != '-' || game_board[i][2] != '-') {
      if (game_board[i][0] == game_board[i][1] &&
        game_board[i][1] == game_board[i][2]) {
        hasWon = 1;
        break;
      }
    }
  }

  //vertical
  for (int i = 0; i < 3; i++) {
    if (game_board[0][i] != '-' || game_board[1][i]!='-' || game_board[2][i] != '-') {
      if (game_board[0][i] == game_board[1][i] &&
        game_board[1][i] == game_board[2][i]) {
        hasWon = 1;
        break;
      }
    }
  }

  //diagonal
  if (game_board[0][0] != '-' || game_board[1][1] != '-' || game_board[2][2] != '-') {
    if (game_board[0][0] == game_board[1][1] &&
      game_board[1][1] == game_board[2][2]) {
      hasWon = 1;
    }
  }
  if (game_board[0][2] != '-' || game_board[1][1] != '-' || game_board[2][0] != '-') {
    if (game_board[0][2] == game_board[1][1] &&
      game_board[1][1] == game_board[2][0]) {
      hasWon = 1;
    }
  }
  if (hasWon) return 1;

  //Tie
  int isTie = 1;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (game_board[i][j] == '-') {
        isTie = 0;
        break;
      }
    }
    if (isTie == 0) break;
  }
  if (isTie == 1) return 2;
  return 0;
}

int update_game_board(int index) {
  const char *idx[] = { "00", "01", "02", "10", "11", "12", "20", "21", "22" };
  int idx1 = idx[index - 1][0]-'0';
  int idx2 = idx[index - 1][1]-'0';
  if(game_board[idx1][idx2]=='-') {
  game_board[idx1][idx2] = currentPlayer->sign;
  }
  else {
  return 4;
  }
}

void win_or_tie_message(int val) {
  if (val == 1) {
    print_game_board();
    printf("Congratulations!!!!\nThe Winner is %s.\n\n", currentPlayer->name);
    return;
  }
  if (val == 2) {
    print_game_board();
    printf("Dammit!!!!\nIt got %s and %s in a Tie.", player1.name, player2.name);
    return;
  }
}


int main() {
  int index;
  player1.sign = 'X';
  player2.sign = 'O';
  printf("Enter the Name of Player 1: ");
  scanf("%s", player1.name);
  printf("Player 1 is: %s (%c)\n\n", player1.name, player1.sign);
  printf("Enter the Name of Player 2: ");
  scanf("%s", player2.name);
  printf("Player 2 is: %s (%c)\n\n", player2.name, player2.sign);
  currentPlayer=&player1;
  

  while (1) {
    print_game_board() ;
    printf("It's %s's turn\n", currentPlayer->name);
    printf("Enter a Number in the range of (1-9): ");
    scanf("%d", &index);
    if (index < 1 || index > 9) {
      printf("Error!!!!!!\nPlease enter a valid number in the range of (1-9).\n\n");
      continue;
    }
    printf("\n");
    int res = update_game_board(index);
    if(res==4) {
    	printf("Error!!!!\nSelect another number as the place is already occupied by a sign.\n\n");
        continue;
    }
    int val = check_win_or_lose();
    if (val != 0) {
      win_or_tie_message(val);
      break;
    }
    switch_player_turn();
  }
  return 0;
}