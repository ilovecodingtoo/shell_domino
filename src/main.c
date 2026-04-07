/**
* @file main.c
* @author Lago Davide
* @mainpage main Domino program
* @section intro_sec Introduzione
* 
* Il programma consiste in una simulazione a computer del tradizionale gioco del domino.
* 
* Oltre alle classiche 21 tessere con tutte le combinazioni dei numeri da 1 a 6, sono previste anche 3 tessere speciali:
* 
*  - [0|0] può essere accostata ad ogni tessera sul piano di gioco
*  - [11|11] copia il numero adiacente dopo aver aumentato di 1 tutti numeri delle tessere sul piano di gioco
*  - [12|21] copia in modo simmetrico la tessera adiacente
* 
* Il giocatore ha la possibilità di scegliere le tessere con cui giocare, o di riceverne generate casualmente dall'apposito algoritmo.
* Inoltre, si può scegliere di giocare in 3 diverse modalità:
* 
* @subsection interactive_mode Modalità Interattiva
* 
* Il giocatore può scegliere le tessere da piazzare su un piano di gioco orizzontale, dapprima scegliendo la tessera iniziale,
* dopodichè completando il set finale attraverso le seguenti mosse:
* 
*  - L posiziona la tessera selezionata a sinistra del set aggiornato
*  - R posiziona la tessera selezionata a destra del set aggiornato
*  - D rimuove la tessera selezionata dal set di partenza
* 
* Le mosse scelte hanno il formato MOVE[n1|n2] e, prima di essere attuate, ne viene controllata la legittimità.
* Una volta che il set di partenza è vuoto, viene restituito il punteggio totale.
* 
* @subsection ai_mode Modalità AI
* 
* Dato un set di partenza, l'apposito algoritmo lo risolve autonomamente e ne restituisce il punteggio totale.
* 
* @subsection bidimensional_mode Modalità 2D
* 
* Differisce dalla modalità interattiva solo per una mossa aggiuntiva:
* 
*  - V posiziona la tessera selezionata in verticale, spostando il campo d'azione alla riga sotto.
* 
*/
#include "main.h"

void create_set(int* set, const int size, const int mode){
  int n1;
  int n2;

  for(int i = 0; i < size; i++){
    do{
      printf("\nEnter the first number of tile %d: ", i+1);
      scanf("%d", &n1);
    }
    while(n1 < 0 || (n1 > 6 && (n1 != 11 && n1 != 12)) || (mode == 3 && (n1 == 0 || n1 == 11 || n1 == 12)));
    do{
      printf("\nEnter the second number of tile %d: ", i+1);
      scanf("%d", &n2);
    }
    while(n2 < 0 || (n2 > 6 && n2 < 11) || (n2 > 11 && n2 < 21) || n2 > 21 || 
         (n1 == 0 && n2 != 0) || (n1 == 11 && n2 != 11) || (n1 == 12 && n2 != 21) || 
         (n1 != 0 && n2 == 0) || (n1 != 11 && n2 == 11) || (n1 != 12 && n2 == 21));

    set[i * 2] = n1;
    set[i * 2 + 1] = n2;
  }
}

void random_tiles(int* set, const int size){
  for(int i = 0, j = size*2, rem = 0; i < size*2; i++, j--){
    set[i] = (j+rem)%6;
    if(set[i] == 0) set[i] = 6;
    rem = set[i];
  }
}

void interactive_mode(int* set, int* size){
  int n1;
  int n2;
  char next_move;
  int final_set[*size * 2];
  for(int i = 0; i < *size * 2; i++) final_set[i] = -1;
  int final_set_size = 0;
  int total_score = 0;

  printf("\nAvailable moves:\n - L to move left\n - R to move right\n - D to discard\n\n");
  print_set(set, *size);
  printf("\n\nSelect your first tile:\n");
  do scanf("%d%d", &n1, &n2); while(!is_in(set, *size, n1, n2) || n1 == 11 || n1 == 12 || n2 == 12);
  final_set[0] = n1;
  final_set[1] = n2;
  total_score += n1 + n2;
  discard(set, size, n1, n2);
  final_set_size++;

  while(*size > 0){
    printf("\nYour updated set:\n");
    print_set(final_set, final_set_size);
    printf("\n\nRemaining tiles:\n");
    print_set(set, *size);
    printf("\n\nSelect your next move:\n");
    do scanf("%c%d%d", &next_move, &n1, &n2);
    while((next_move != 'L' && next_move != 'R' && next_move != 'D') || !is_in(set, *size, n1, n2));
    if(next_move == 'L'){
      if(n1 == 11){
        push_front(final_set, &final_set_size, final_set[0], final_set[0]);
        total_score = 0;
        for(int i = 0; i < final_set_size * 2; i++){
          final_set[i] += 1;
          if(final_set[i] == 7) final_set[i] = 1;
          total_score += final_set[i];
        }
        discard(set, size, 11, 11);
      }
      else if(n1 == 12 || n2 == 12){
        push_front(final_set, &final_set_size, final_set[1], final_set[0]);
        total_score += final_set[0] + final_set[1];
        discard(set, size, 12, 21);
      }
      else if(n1 == 0){
        push_front(final_set, &final_set_size, 0, 0);
        discard(set, size, 0, 0);
      }
      else if(final_set[0] == 0){
        push_front(final_set, &final_set_size, n1, n2);
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
      else if(final_set[0] != n1 && final_set[0] != n2) printf("\nInvalid move! Try again.\n");
      else{
        push_front(final_set, &final_set_size, n1, n2);
        discard(set, size, n1, n2);
        total_score += n1 + n2;
      }
    }
    else if(next_move == 'R'){
      if(n1 == 11){
        push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 1]);
        total_score = 0;
        for(int i = 0; i < final_set_size * 2; i++){
          final_set[i] += 1;
          if(final_set[i] == 7) final_set[i] = 1;
          total_score += final_set[i];
        }
        discard(set, size, 11, 11);
      }
      else if(n1 == 12 || n2 == 12){
        push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 2]);
        total_score += final_set[0] + final_set[1];
        discard(set, size, 12, 21);
      }
      else if(n1 == 0){
        push_back(final_set, &final_set_size, 0, 0);
        discard(set, size, 0, 0);
      }
      else if(final_set[0] == 0){
        push_back(final_set, &final_set_size, n1, n2);
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
      else if(final_set[final_set_size * 2 -1] != n1 && final_set[final_set_size * 2 - 1] != n2) printf("\nInvalid move! Try again.\n");
      else{
        push_back(final_set, &final_set_size, n1, n2);
        discard(set, size, n1, n2);
        total_score += n1 + n2;
      }
    }
    else discard(set, size, n1, n2);
  }
  printf("\nYour final set:\n");
  print_set(final_set, final_set_size);
  printf("\n\nYour total score is %d points.", total_score);
}

void ai_mode(int* set, int* size){
  int equal[*size * 2];
  int equal_size = 0;
  int special[*size * 2];
  int special_size = 0;
  int other[*size * 2];
  int other_size = 0;
  int final_set[*size * 2];
  int final_set_size = 0;
  int total_score = 0;

  for(int i = 0; i < *size * 2; i++){
    equal[i] = -1;
    special[i] = -1;
    other[i] = -1;
    final_set[i] = -1;
  }
  for(int i = 0; i < *size * 2; i += 2){
    if(set[i] == 0 || set[i] == 11 || set[i] == 12){
      special[special_size * 2] = set[i];
      special[special_size * 2 + 1] = set[i + 1];
      special_size++;
    }
    else if(set[i] == set[i+1]){
      equal[equal_size * 2] = set[i];
      equal[equal_size * 2 + 1] = set[i + 1];
      equal_size++;
    }
    else{
      other[other_size * 2] = set[i];
      other[other_size * 2 + 1] = set[i + 1];
      other_size++;
    }
  }
  printf("\nThis is how it started:\n\n");
  print_set(set, *size);
  if(equal_size != 0){
    final_set[0] = equal[0];
    final_set[1] = equal[1];
    final_set_size++;
    discard(equal, &equal_size, equal[0], equal[1]);
  }
  else if(other_size != 0){
    final_set[0] = other[0];
    final_set[1] = other[1];
    final_set_size++;
    discard(other, &other_size, other[0], other[1]);
  }
  else{
    bool valid = false;
    for(int i = 0; i < special_size && !valid; i++){
      if(special[i * 2] == 0){
        final_set[0] = 0;
        final_set[1] = 0;
        final_set_size++;
        discard(special, &special_size, 0, 0);
        valid = true;
      }
    }
  }
  while(equal_size > 0 || other_size > 0 || special_size > 0){
    bool compatible = false;
    for(int i = 0; i < equal_size * 2; i += 2){
      if(equal[i] == final_set[0] || final_set[0] == 0){
        push_front(final_set, &final_set_size, equal[i], equal[i]);
        discard(equal, &equal_size, equal[i], equal[i]);
        compatible = true;
      }
      else if(equal[i] == final_set[final_set_size * 2 - 1] || final_set[final_set_size * 2 - 1] == 0){
        push_back(final_set, &final_set_size, equal[i], equal[i]);
        discard(equal, &equal_size, equal[i], equal[i]);
        compatible = true;
      }
    }
    for(int i = 0; i < other_size; i++){
      if(other[i * 2] == final_set[0] || other[i * 2 + 1] == final_set[0] || final_set[0] == 0){
        push_front(final_set, &final_set_size, other[i * 2], other[i * 2 + 1]);
        discard(other, &other_size, other[i * 2], other[i * 2 + 1]);
        compatible = true;
        break;
      }
      else if(other[i * 2] == final_set[final_set_size * 2 - 1] || other[i * 2 + 1] == final_set[final_set_size * 2 - 1] || final_set[final_set_size * 2 - 1] == 0){
        push_back(final_set, &final_set_size, other[i * 2], other[i * 2 + 1]);
        discard(other, &other_size, other[i * 2], other[i * 2 + 1]);
        compatible = true;
        break;
      }
    }
    if(!compatible){
      if(equal_size == 0 && other_size == 0){
        for(int i = 0; i < special_size; i++){
          if(special[i * 2] == 0){
            push_back(final_set, &final_set_size, 0, 0);
            discard(special, &special_size, 0, 0);
          }
          else if(special[i * 2] == 12){
            push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 2]);
            discard(special, &special_size, 12, 21);
          }
          else if(special[i * 2] == 11){
            push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 1]);
            discard(special, &special_size, 11, 11);
            for(int j = 0; j < final_set_size * 2; j++){
              final_set[j] += 1;
              if(final_set[j] == 7) final_set[j] = 1;
            }
          }
        }
      }
      else{
        bool go_with_0 = false;
        bool go_with_11 = false;
        bool go_with_12 = false;
        for(int i = 0; i < special_size; i++){
          if(special[i * 2] == 0){
            push_back(final_set, &final_set_size, 0, 0);
            discard(special, &special_size, 0, 0);
            go_with_0 = true;
            break;
          }
          else if(special[i * 2] == 11){
            for(int j = 0; j < equal_size; j++){
              if(equal[j * 2] == final_set[0] + 1 || equal[j * 2] == final_set[final_set_size * 2 - 1] + 1 || (final_set[0] + 1 == 7 && equal[j * 2] == 1) ||
                (final_set[final_set_size * 2 - 1] + 1 == 7 && equal[j * 2] == 1)){
                push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 1]);
                discard(special, &special_size, 11, 11);
                for(int k = 0; k < final_set_size * 2; k++){
                  final_set[k] += 1;
                  if(final_set[k] == 7) final_set[k] = 1;
                }
                go_with_11 = true;
                break;
              }
            }
            if(!go_with_11){
              for(int j = 0; j < other_size; j++){
                if(other[j * 2] == final_set[0] + 1 || other[j * 2 + 1] == final_set[0] + 1 || other[j * 2] == final_set[final_set_size * 2 - 1] + 1 ||
                  other[j * 2 + 1] == final_set[final_set_size * 2 - 1] + 1 || (final_set[0] + 1 == 7 && (other[j * 2] == 1 || other[j * 2 + 1] == 1)) ||
                  (final_set[final_set_size * 2 - 1] + 1 == 7 && (other[j * 2] == 1 || other[j * 2 + 1] == 1))){
                  push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 1]);
                  discard(special, &special_size, 11, 11);
                  for(int k = 0; k < final_set_size * 2; k++){
                    final_set[k] += 1;
                    if(final_set[k] == 7) final_set[k] = 1;
                  }
                  go_with_11 = true;
                  break;
                }
              }
            }
            if(go_with_11) break;
          }
          else if(special[i * 2] == 12){
            for(int j = 0; j < equal_size; j++){
              if(equal[j * 2] == final_set[1]){
                push_front(final_set, &final_set_size, final_set[0], final_set[1]);
                discard(special, &special_size, 12, 21);
                go_with_12 = true;
                break;
              }
              else if(equal[j * 2] == final_set[final_set_size * 2 - 2]){
                push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 2]);
                discard(special, &special_size, 12, 21);
                go_with_12 = true;
                break;
              }
            }
            if(!go_with_12){
              for(int j = 0; j < other_size; j++){
                if(other[j * 2] == final_set[1] || other[j * 2 + 1] == final_set[1]){
                  push_front(final_set, &final_set_size, final_set[0], final_set[1]);
                  discard(special, &special_size, 12, 21);
                  go_with_12 = true;
                  break;
                }
                else if(other[j * 2] == final_set[final_set_size * 2 - 2] || other[j * 2 + 1] == final_set[final_set_size * 2 - 2]){
                  push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 2]);
                  discard(special, &special_size, 12, 21);
                  go_with_12 = true;
                  break;
                }
              }
            }
            if(go_with_12) break;
          }
        }
        if(!go_with_0 && !go_with_11 && !go_with_12){
          if(special_size == 0){
            for(int i = 0; i < equal_size * 2; i++) equal[i] = -1;
            for(int i = 0; i < other_size * 2; i++) other[i] = -1;
            equal_size = 0;
            other_size = 0;
          }
          else{
            if(is_in(special, special_size, 11, 11)){
              push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 1]);
              discard(special, &special_size, 11, 11);
              for(int k = 0; k < final_set_size * 2; k++){
                final_set[k] += 1;
                if(final_set[k] == 7) final_set[k] = 1;
              }
            }
            else if(is_in(special, special_size, 12, 21)){
              push_back(final_set, &final_set_size, final_set[final_set_size * 2 - 1], final_set[final_set_size * 2 - 2]);
              discard(special, &special_size, 12, 21);
            }
          }
        }
      }
    }
  }
  for(int i = 0; i < final_set_size * 2; i++) total_score += final_set[i];
  printf("\n\n...and here is how it finally looks:\n");
  print_set(final_set, final_set_size);
  printf("\n\nThe total score is %d points.", total_score);
}

void bidimensional_mode(int* set, int* size){
  int n1;
  int n2;
  char next_move;
  int final_set[*size * 2][*size * 2];
  int final_set_size = *size * 2;
  int total_score = 0;
  int vertical_pos[*size * 2];
  int current_row = 0;

  for(int i = 0; i < final_set_size; i++) for(int j = 0; j < final_set_size; j++) final_set[i][j] = 0;
  for(int i = 0; i < *size * 2; i++) vertical_pos[i] = -1;

  printf("\nAvailable moves:\n - L to move left\n - R to move right\n - D to discard\n - V to verticalize\n\n");
  print_set(set, *size);
  printf("\n\nSelect your first tile:\n");
  do scanf("%d%d", &n1, &n2); while(!is_in(set, *size, n1, n2));
  final_set[0][0] = n1;
  final_set[0][1] = n2;
  total_score += n1 + n2;
  discard(set, size, n1, n2);

  while(*size > 0){
    printf("\nYour updated set:\n");
    print_2d_set(&final_set[0][0], final_set_size, vertical_pos, current_row);
    printf("\n\nRemaining tiles:\n");
    print_set(set, *size);
    printf("\n\nSelect your next move:\n");
    do scanf("%c%d%d", &next_move, &n1, &n2);
    while((next_move != 'L' && next_move != 'R' && next_move != 'D' && next_move != 'V') || !is_in(set, *size, n1, n2));
    if(next_move == 'L'){
      int i = 0;
      while(final_set[current_row][i] == 0) i++;
      if(final_set[current_row][i] != n1 && final_set[current_row][i] != n2) printf("\nInvalid move! Try again.\n");
      else{
        if(i == 0){
          for(int k = 0; k <= current_row; k++){
            for(int j = final_set_size - 1; j > 1; j -= 2){
              final_set[k][j] = final_set[k][j-2];
              final_set[k][j-1] = final_set[k][j-3];
            }
            final_set[k][0] = 0;
            final_set[k][1] = 0;
          }
          for(int k = 0; k < final_set_size; k++) if(vertical_pos[k] != -1) vertical_pos[k] += 2;
          i = 2;
        }
        if(i == 1){
          for(int k = 0; k <= current_row; k++){
            for(int j = final_set_size - 1; j > 0; j--) final_set[k][j] = final_set[k][j-1];
            final_set[k][0] = 0;
          }
          for(int k = 0; k < final_set_size; k++) if(vertical_pos[k] != -1) vertical_pos[k] += 1;
          i = 2;
        }
        if(final_set[current_row][i] == n1){
          final_set[current_row][i-1] = n1;
          final_set[current_row][i-2] = n2;
        }
        else{
          final_set[current_row][i-1] = n2;
          final_set[current_row][i-2] = n1;
        }
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
    }
    else if(next_move == 'R'){
      int i = 0;
      while(final_set[current_row][i] == 0) i++;
      while(final_set[current_row][i] != 0) i++;
      if(final_set[current_row][i-1] != n1 && final_set[current_row][i-1] != n2) printf("\nInvalid move! Try again.\n");
      else{
        if(final_set[current_row][i-1] == n1){
          final_set[current_row][i] = n1;
          final_set[current_row][i+1] = n2;
        }
        else{
          final_set[current_row][i] = n2;
          final_set[current_row][i+1] = n1;
        }
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
    }
    else if(next_move == 'V'){
      int i = final_set_size - 1;
      while(final_set[current_row][i] == 0) i--;
      if(final_set[current_row][i] == n1){
        final_set[current_row][i+1] = n1;
        final_set[current_row+1][i+1] = n2;
        vertical_pos[current_row * 2 + 1] = i + 1;
        vertical_pos[current_row * 2 + 2] = i + 1;
        current_row++;
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
      else if(final_set[current_row][i] == n2){
        final_set[current_row][i+1] = n2;
        final_set[current_row+1][i+1] = n1;
        vertical_pos[current_row * 2 + 1] = i + 1;
        vertical_pos[current_row * 2 + 2] = i + 1;
        current_row++;
        total_score += n1 + n2;
        discard(set, size, n1, n2);
      }
      else{
        i = 0;
        while(final_set[current_row][i] == 0) i++;
        if(final_set[current_row][i] != n1 && final_set[current_row][i] != n2) printf("\nInvalid move! Try again.\n");
        else{
          if(i == 0){
            for(int k = 0; k <= current_row; k++){
              for(int j = final_set_size - 1; j > 0; j--) final_set[k][j] = final_set[k][j-1];
              final_set[k][0] = 0;
            }
            i++;
            for(int k = 0; k < final_set_size; k++) if(vertical_pos[k] != -1) vertical_pos[k] += 1;
          }
          if(final_set[current_row][i] == n1){
            final_set[current_row][i-1] = n1;
            final_set[current_row+1][i-1] = n2;
          }
          else{
            final_set[current_row][i-1] = n2;
            final_set[current_row+1][i-1] = n1;
          }
          vertical_pos[current_row * 2 + 1] = i - 1;
          vertical_pos[current_row * 2 + 2] = i - 1;
          current_row++;
          total_score += n1 + n2;
          discard(set, size, n1, n2);
        }
      }
    }
    else discard(set, size, n1, n2);
  }
  printf("\nYour final set:\n");
  print_2d_set(&final_set[0][0], final_set_size, vertical_pos, current_row);
  printf("\nYour total score is %d points.", total_score);
}

bool is_in(int* set, const int size, const int n1, const int n2){
  for(int i = 0; i < size; i++)
    if((set[i * 2] == n1 && set[i * 2 + 1] == n2) || (set[i * 2] == n2 && set[i * 2 + 1] == n1)) return true;
  return false;
}

void discard(int* set, int* size, const int n1, const int n2){
  for(int i = 0; i < *size; i++){
    if((set[i * 2] == n1 && set[i * 2 + 1] == n2) || (set[i * 2] == n2 && set[i * 2 + 1] == n1)){
      for(int j = i * 2; j < *size * 2 - 2; j++) set[j] = set[j + 2];
      set[*size * 2 - 2] = -1;
      set[*size * 2 - 1] = -1;
      *size -= 1;
      return;
    }
  }
}

void push_front(int* set, int* size, const int n1, const int n2){
  for(int i = *size * 2 + 1; i >= 2; i--) set[i] = set[i - 2];
  if(set[2] == n2){
    set[0] = n1;
    set[1] = n2;
  }
  else{
    set[0] = n2;
    set[1] = n1;
  }
  *size += 1;
}

void push_back(int* set, int* size, const int n1, const int n2){
  if(set[*size * 2 -1] == n1){
    set[*size * 2] = n1;
    set[*size * 2 + 1] = n2;
  }
  else{
    set[*size * 2] = n2;
    set[*size * 2 + 1] = n1;
  }
  *size += 1;
}

void print_set(int* set, const int size){
  for(int i = 0; i < size; i++) printf("[%d|%d]", set[i * 2], set[i * 2 + 1]);
}

void print_2d_set(int* set, const int size, int* vertical_pos, const int total_rows){
  int i = 0;
  int current_row = 0;

  while(current_row <= total_rows){
    while(i < size *(current_row + 1)){
      if((i == size * (current_row + 1) - 1 && set[i] != 0) || i - current_row * size == vertical_pos[current_row * 2] || 
          i - current_row * size == vertical_pos[current_row * 2 + 1]){
        printf("[%d]", set[i]);
        i++;
      }
      else if(set[i] ==0){
        printf("   ");
        i ++;
      }
      else{
        printf("[%d::%d]", set[i], set[i+1]);
        i += 2;
      }
    }
    printf("\n");
    current_row++;
  }
}

int main(void) {
  int mode;
  int size;
  int choice;

  printf("Select mode:\n - 1 interactive\n - 2 ai\n - 3 2d\n");
  do scanf("%d", &mode); while(mode < 1 || mode > 3);

  printf("\nEnter the number of tiles:\n");
  do scanf("%d", &size); while(size < 1);
  int set[size * 2];

  printf("\nSelect your preference:\n - 1 receive random tiles\n - 2 chose your own tiles\n");
  do scanf("%d", &choice); while(choice < 1 || choice > 2);

  if(choice == 1) random_tiles(set, size);
  else create_set(set, size, mode);

  if(mode == 1) interactive_mode(set, &size);
  else if(mode == 2) ai_mode(set, &size);
  else bidimensional_mode(set, &size);
  
  return 0;
}