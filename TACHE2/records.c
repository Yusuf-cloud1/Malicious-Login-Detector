#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "records.h"

/* ============ Tableau dynamique ============ */

void ra_init(RecordArray *ra, int initial_capacity) {
    ra->size = 0;
    ra->capacity = initial_capacity > 0 ? initial_capacity : 1;
    ra->data = (LoginRecord *)malloc(ra->capacity * sizeof(LoginRecord));
    if (!ra->data) {
        fprintf(stderr, "Erreur d'allocation memoire dans ra_init\n");
        exit(EXIT_FAILURE);
    }
}

void ra_push_back(RecordArray *ra, LoginRecord rec) {
    if (ra->size >= ra->capacity) {
        // doubler la capacité
        ra->capacity *= 2;
        LoginRecord *new_data = (LoginRecord *)realloc(
            ra->data, ra->capacity * sizeof(LoginRecord)
        );
        if (!new_data) {
            fprintf(stderr, "Erreur de realloc dans ra_push_back\n");
            free(ra->data);
            exit(EXIT_FAILURE);
        }
        ra->data = new_data;
    }
    ra->data[ra->size++] = rec;
}

void ra_print(const RecordArray *ra) {
    printf("RecordArray (size=%d, capacity=%d):\n", ra->size, ra->capacity);
    for (int i = 0; i < ra->size; i++) {
        printf("%d: user=%s, ip=%s, status=%d, ts=%ld\n",
               i,
               ra->data[i].username,
               ra->data[i].ip,
               ra->data[i].status,
               ra->data[i].timestamp);
    }
}

void ra_free(RecordArray *ra) {
    free(ra->data);
    ra->data = NULL;
    ra->size = 0;
    ra->capacity = 0;
}

/* ============ Liste chaînée ============ */

void rl_init(RecordList *rl) {
    rl->head = NULL;
    rl->size = 0;
}

void rl_push_front(RecordList *rl, LoginRecord rec) {
    RecordNode *node = (RecordNode *)malloc(sizeof(RecordNode));
    if (!node) {
        fprintf(stderr, "Erreur d'allocation memoire dans rl_push_front\n");
        exit(EXIT_FAILURE);
    }
    node->rec = rec;
    node->next = rl->head;
    rl->head = node;
    rl->size++;
}

void rl_traverse(const RecordList *rl) {
    printf("RecordList (size=%d):\n", rl->size);
    RecordNode *cur = rl->head;
    int i = 0;
    while (cur) {
        printf("%d: user=%s, ip=%s, status=%d, ts=%ld\n",
               i,
               cur->rec.username,
               cur->rec.ip,
               cur->rec.status,
               cur->rec.timestamp);
        cur = cur->next;
        i++;
    }
}

void rl_free(RecordList *rl) {
    RecordNode *cur = rl->head;
    while (cur) {
        RecordNode *next = cur->next;
        free(cur);
        cur = next;
    }
    rl->head = NULL;
    rl->size = 0;
}

/* ============ Petit main de test (optionnel) ============ */
/*
int main(void) {
    RecordArray ra;
    ra_init(&ra, 2);

    LoginRecord r1 = {"alice", "1.1.1.1", 0, 123456};
    LoginRecord r2 = {"bob",   "2.2.2.2", 1, 123457};
    ra_push_back(&ra, r1);
    ra_push_back(&ra, r2);
    ra_print(&ra);
    ra_free(&ra);

    RecordList rl;
    rl_init(&rl);
    rl_push_front(&rl, r1);
    rl_push_front(&rl, r2);
    rl_traverse(&rl);
    rl_free(&rl);

    return 0;
}
*/
