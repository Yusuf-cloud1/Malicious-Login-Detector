#ifndef QUEUE_SIM_H
#define QUEUE_SIM_H

#include "records.h"   // pour MAX_USER_LEN, MAX_IP_LEN

#define QUEUE_MAX 1024

// Requête de login à traiter
typedef struct {
    char username[MAX_USER_LEN];
    char ip[MAX_IP_LEN];
    int status;      // 0 = échec (optionnel ici), 1 = succès
    long timestamp;
    int risk_level;  // 0 = normal, 1 = IP à risque
} LoginRequest;

// File FIFO simple (tableau circulaire)
typedef struct {
    LoginRequest data[QUEUE_MAX];
    int front;
    int rear;
    int size;
} Queue;

// Initialisation
void q_init(Queue *q);

// Test vide / plein
int  q_is_empty(Queue *q);
int  q_is_full(Queue *q);

// Enfiler / défiler
void q_enqueue(Queue *q, LoginRequest req);
LoginRequest q_dequeue(Queue *q);

// ================== Priority Queue simple ==================
// Utilise deux files internes : highRisk et normal

// Ajoute la requête dans la bonne file selon risk_level
void pq_enqueue(Queue *high, Queue *normal, LoginRequest req);

// Défile une requête : d'abord dans high, sinon normal
// Retourne 1 si succès, 0 si les deux files sont vides
int pq_dequeue(Queue *high, Queue *normal, LoginRequest *out);

#endif
