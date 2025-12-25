#ifndef RECORDS_H
#define RECORDS_H

#define MAX_USER_LEN 32
#define MAX_IP_LEN   32

// Une tentative de login (une ligne du CSV)
typedef struct {
    char username[MAX_USER_LEN];
    char ip[MAX_IP_LEN];
    int status;      // 0 = échec, 1 = succès
    long timestamp;
} LoginRecord;

/* ================= Tableau dynamique ================= */

typedef struct {
    LoginRecord *data; // pointeur vers le tableau
    int size;          // nombre d'éléments utilisés
    int capacity;      // capacité allouée
} RecordArray;

// Initialise le tableau dynamique
void ra_init(RecordArray *ra, int initial_capacity);

// Ajoute un élément à la fin du tableau (redimensionne si besoin)
void ra_push_back(RecordArray *ra, LoginRecord rec);

// Affiche le contenu (pour tests)
void ra_print(const RecordArray *ra);

// Libère la mémoire
void ra_free(RecordArray *ra);

/* ================= Liste chaînée ================= */

typedef struct RecordNode {
    LoginRecord rec;
    struct RecordNode *next;
} RecordNode;

typedef struct {
    RecordNode *head;
    int size;
} RecordList;

// Initialise la liste
void rl_init(RecordList *rl);

// Ajoute en tête (simple pour commencer)
void rl_push_front(RecordList *rl, LoginRecord rec);

// Parcours et affiche la liste (pour tests)
void rl_traverse(const RecordList *rl);

// Libère la mémoire
void rl_free(RecordList *rl);

#endif
