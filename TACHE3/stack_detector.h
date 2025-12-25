#ifndef STACK_DETECTOR_H
#define STACK_DETECTOR_H

#include "records.h"   // pour LoginRecord
#include "sorting.h"   // pour UserStats

#define MAX_ATTEMPTS_PER_USER 32   // profondeur max de la pile
#define MAX_USERS_STACK       1000 // doit être cohérent avec ton projet

// Pile simple d'entiers (0 = fail, 1 = success)
typedef struct {
    int data[MAX_ATTEMPTS_PER_USER];
    int top;   // index du sommet (-1 si vide)
} Stack;

// Fonctions de base de la pile
void stack_init(Stack *s);
int  stack_is_empty(Stack *s);
int  stack_is_full(Stack *s);
void stack_push(Stack *s, int value);
int  stack_pop(Stack *s);     // retourne -1 si vide
int  stack_peek(Stack *s);    // retourne -1 si vide

// Détecte si les k derniers éléments de la pile sont des échecs (0)
int is_user_suspicious(Stack *s, int k);

// Construit les piles par utilisateur à partir des logs
// get_user_index(username) doit renvoyer l'indice de l'utilisateur (0..nb_users-1)
void build_user_stacks(const RecordArray *ra,
                       Stack userStacks[],
                       int nb_users,
                       int (*get_user_index)(const char *username));

// Met à jour un tableau suspicious[i] = 1 si user i est suspect, 0 sinon
void update_suspicious_users(Stack userStacks[],
                             int nb_users,
                             int k,
                             int suspicious[]);

#endif
