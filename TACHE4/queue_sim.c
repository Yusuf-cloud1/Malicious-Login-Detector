#include <stdio.h>
#include <stdlib.h>
#include "queue_sim.h"

/* ========== File FIFO simple ========== */

void q_init(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

int q_is_empty(Queue *q) {
    return q->size == 0;
}

int q_is_full(Queue *q) {
    return q->size == QUEUE_MAX;
}

void q_enqueue(Queue *q, LoginRequest req) {
    if (q_is_full(q)) {
        fprintf(stderr, "Erreur: queue pleine dans q_enqueue\n");
        return;
    }
    q->data[q->rear] = req;
    q->rear = (q->rear + 1) % QUEUE_MAX;
    q->size++;
}

LoginRequest q_dequeue(Queue *q) {
    LoginRequest dummy;
    if (q_is_empty(q)) {
        fprintf(stderr, "Erreur: queue vide dans q_dequeue, retour dummy\n");
        // remplir dummy avec des valeurs neutres
        dummy.username[0] = '\0';
        dummy.ip[0] = '\0';
        dummy.status = -1;
        dummy.timestamp = 0;
        dummy.risk_level = 0;
        return dummy;
    }
    LoginRequest res = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_MAX;
    q->size--;
    return res;
}

/* ========== Priority Queue simple (2 files) ========== */

void pq_enqueue(Queue *high, Queue *normal, LoginRequest req) {
    if (req.risk_level == 1) {
        q_enqueue(high, req);
    } else {
        q_enqueue(normal, req);
    }
}

int pq_dequeue(Queue *high, Queue *normal, LoginRequest *out) {
    if (!q_is_empty(high)) {
        *out = q_dequeue(high);
        return 1;
    }
    if (!q_is_empty(normal)) {
        *out = q_dequeue(normal);
        return 1;
    }
    return 0; // aucune requête
}

/* ========== Petit main de test (optionnel) ========== */
/*
int main(void) {
    Queue q;
    q_init(&q);

    LoginRequest r1 = {"alice", "1.1.1.1", 0, 1, 0};
    LoginRequest r2 = {"bob",   "2.2.2.2", 0, 2, 0};
    LoginRequest r3 = {"eve",   "3.3.3.3", 0, 3, 1}; // IP à risque

    q_enqueue(&q, r1);
    q_enqueue(&q, r2);
    q_enqueue(&q, r3);

    while (!q_is_empty(&q)) {
        LoginRequest r = q_dequeue(&q);
        printf("FIFO: %s (%s), risk=%d\n", r.username, r.ip, r.risk_level);
    }

    Queue high, normal;
    q_init(&high); q_init(&normal);
    pq_enqueue(&high, &normal, r1);
    pq_enqueue(&high, &normal, r2);
    pq_enqueue(&high, &normal, r3);

    LoginRequest out;
    while (pq_dequeue(&high, &normal, &out)) {
        printf("PQ: %s (%s), risk=%d\n", out.username, out.ip, out.risk_level);
    }

    return 0;
}
*/
