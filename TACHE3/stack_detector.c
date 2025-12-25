#include <stdio.h>
#include "stack_detector.h"
#include <string.h>

/* ========== Fonctions de base de la pile ========== */

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_is_empty(Stack *s) {
    return s->top < 0;
}

int stack_is_full(Stack *s) {
    return s->top >= MAX_ATTEMPTS_PER_USER - 1;
}

void stack_push(Stack *s, int value) {
    if (stack_is_full(s)) {
        // stratégie simple : si plein, on décale tout vers le bas et on ajoute au sommet
        for (int i = 1; i <= s->top; i++) {
            s->data[i - 1] = s->data[i];
        }
        s->data[s->top] = value;
    } else {
        s->data[++(s->top)] = value;
    }
}

int stack_pop(Stack *s) {
    if (stack_is_empty(s)) {
        return -1;
    }
    return s->data[(s->top)--];
}

int stack_peek(Stack *s) {
    if (stack_is_empty(s)) {
        return -1;
    }
    return s->data[s->top];
}

/* ========== Détection k échecs consécutifs ========== */

int is_user_suspicious(Stack *s, int k) {
    if (s->top + 1 < k) {
        // pas assez d'éléments
        return 0;
    }
    // vérifier les k derniers éléments (de la fin vers le début)
    for (int i = 0; i < k; i++) {
        int idx = s->top - i;
        if (s->data[idx] != 0) { // 0 = échec
            return 0;
        }
    }
    return 1;
}

/* ========== Construction des piles par utilisateur ========== */

void build_user_stacks(const RecordArray *ra,
                       Stack userStacks[],
                       int nb_users,
                       int (*get_user_index)(const char *username)) {
    // initialiser toutes les piles
    for (int i = 0; i < nb_users; i++) {
        stack_init(&userStacks[i]);
    }

    // parcourir tous les logs
    for (int i = 0; i < ra->size; i++) {
        LoginRecord rec = ra->data[i];
        int idx = get_user_index(rec.username);
        if (idx < 0 || idx >= nb_users) {
            // utilisateur inconnu, on ignore
            continue;
        }
        int value = (rec.status == 0) ? 0 : 1; // 0 = fail, 1 = success
        stack_push(&userStacks[idx], value);
    }
}

/* ========== Mise à jour du tableau suspicious[] ========== */

void update_suspicious_users(Stack userStacks[],
                             int nb_users,
                             int k,
                             int suspicious[]) {
    for (int i = 0; i < nb_users; i++) {
        suspicious[i] = is_user_suspicious(&userStacks[i], k);
    }
}

/* ========== Petit main de test (optionnel) ========== */
/*
#include "records.h"

static int test_get_user_index(const char *username) {
    if (strcmp(username, "alice") == 0) return 0;
    if (strcmp(username, "bob") == 0) return 1;
    return -1;
}

int main(void) {
    RecordArray ra;
    ra_init(&ra, 4);

    LoginRecord r1 = {"alice", "1.1.1.1", 0, 1};
    LoginRecord r2 = {"alice", "1.1.1.1", 0, 2};
    LoginRecord r3 = {"alice", "1.1.1.1", 0, 3};
    LoginRecord r4 = {"bob",   "2.2.2.2", 1, 4};

    ra_push_back(&ra, r1);
    ra_push_back(&ra, r2);
    ra_push_back(&ra, r3);
    ra_push_back(&ra, r4);

    Stack userStacks[2];
    int suspicious[2];

    build_user_stacks(&ra, userStacks, 2, test_get_user_index);
    update_suspicious_users(userStacks, 2, 3, suspicious);

    printf("alice suspicious = %d\n", suspicious[0]);
    printf("bob   suspicious = %d\n", suspicious[1]);

    ra_free(&ra);
    return 0;
}
*/
