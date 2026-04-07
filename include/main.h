/**
* @file main.h
* @author Lago Davide
* @brief Una libreria contenente gli headers delle funzioni implementate nel gioco del Domino.
* @date 24/06/2024
*/
#include <stdio.h>
#include <stdbool.h>

/**
* Accompagna il giocatore nella creazione di un set personalizzato.
* @param set
* @param size
* @param mode
*/
void create_set(int* set, const int size, const int mode);
/**
* Crea un set iniziale con numeri casuali.
* @param set
* @param size
*/
void random_tiles(int* set, const int size);
/**
* Modalità Interattiva.
* @param set
* @param size
*/
void interactive_mode(int* set, int* size);
/**
* Modalità AI.
* @param set
* @param size
*/
void ai_mode(int* set, int* size);
/**
* Modalità 2D.
* @param set
* @param size
*/
void bidimensional_mode(int* set, int* size);
/**
* Controlla se la tessera rappresentata dai due numeri intercambiabili n1 e n2 è presente nel set.
* @param set
* @param size
* @param n1
* @param n2
* @return true se la tessera è presente, false altrimenti.
*/
bool is_in(int* set, const int size, const int n1, const int n2);
/**
* Rimuove la tessera rappresentata dai due numeri intercambiabili n1 e n2 dal set.
* @param set
* @param size
* @param n1
* @param n2
*/
void discard(int* set, int* size, const int n1, const int n2);
/**
* Posiziona la tessera rappresentata dai due numeri intercambiabili n1 e n2 a sinistra del set.
* @param set
* @param size
* @param n1
* @param n2
*/
void push_front(int* set, int* size, const int n1, const int n2);
/**
* Posiziona la tessera rappresentata dai due numeri intercambiabili n1 e n2 a destra del set.
* @param set
* @param size
* @param n1
* @param n2
*/
void push_back(int* set, int* size, const int n1, const int n2);
/**
* Stampa il set.
* @param set
* @param size
*/
void print_set(int* set, const int size);
/**
* Stampa il set 2d.
* @param set
* @param size
* @param vertical_pos
* @param total_rows
*/
void print_2d_set(int* set, const int size, int* vertical_pos, const int total_rows);