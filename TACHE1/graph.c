#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

/* ========= création de nœud d'adjacence ========= */

static AdjNode *adjnode_new(int v) {
    AdjNode *p = (AdjNode *)malloc(sizeof(AdjNode));
    if (!p) {
        fprintf(stderr, "Erreur malloc adjnode_new\n");
        exit(EXIT_FAILURE);
    }
    p->v = v;
    p->next = NULL;
    return p;
}

/* ========= initialisation du graphe ========= */

void graph_init(Graph *g, int V) {
    g->V = V;
    if (V > MAX_USERS) {
        fprintf(stderr, "Warning: V (%d) > MAX_USERS (%d)\n", V, MAX_USERS);
    }
    for (int i = 0; i < MAX_USERS; i++) {
        g->head[i] = NULL;
    }
}

/* ========= ajout d'arête non orientée ========= */

void graph_add_undirected(Graph *g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->V || v >= g->V) return;

    // v dans la liste de u
    AdjNode *p = adjnode_new(v);
    p->next = g->head[u];
    g->head[u] = p;

    // u dans la liste de v
    p = adjnode_new(u);
    p->next = g->head[v];
    g->head[v] = p;
}

/* ========= affichage du graphe ========= */

void graph_print(const Graph *g, const char *usernames[]) {
    printf("Graphe (comptes comme sommets):\n");
    for (int i = 0; i < g->V; i++) {
        if (usernames)
            printf("%s (%d):", usernames[i], i);
        else
            printf("%d:", i);

        AdjNode *p = g->head[i];
        while (p) {
            if (usernames)
                printf(" %s", usernames[p->v]);
            else
                printf(" %d", p->v);
            p = p->next;
        }
        printf("\n");
    }
}

/* ================== BFS ================== */

typedef struct {
    int data[MAX_USERS];
    int front, rear;
} Queue;

static void q_init(Queue *q) { q->front = q->rear = 0; }
static int  q_empty(Queue *q) { return q->front == q->rear; }
static void q_push(Queue *q, int x) { q->data[q->rear++] = x; }
static int  q_pop(Queue *q) { return q->data[q->front++]; }

void graph_bfs(const Graph *g, int start, const char *usernames[]) {
    int visited[MAX_USERS] = {0};
    Queue q;
    q_init(&q);

    if (start < 0 || start >= g->V) return;

    visited[start] = 1;
    q_push(&q, start);

    printf("BFS depuis %s:\n", usernames ? usernames[start] : "start");
    while (!q_empty(&q)) {
        int u = q_pop(&q);
        if (usernames)
            printf("  Visite %s\n", usernames[u]);
        else
            printf("  Visite %d\n", u);

        AdjNode *p = g->head[u];
        while (p) {
            int v = p->v;
            if (!visited[v]) {
                visited[v] = 1;
                q_push(&q, v);
            }
            p = p->next;
        }
    }
}

/* ================== DFS (pile) ================== */

typedef struct {
    int data[MAX_USERS];
    int top;
} Stack;

static void st_init(Stack *s) { s->top = -1; }
static int  st_empty(Stack *s) { return s->top < 0; }
static void st_push(Stack *s, int x) { s->data[++(s->top)] = x; }
static int  st_pop(Stack *s) { return s->data[(s->top)--]; }
static int  st_peek(Stack *s) { return s->data[s->top]; }

void graph_dfs(const Graph *g, int start, const char *usernames[]) {
    int visited[MAX_USERS] = {0};
    Stack st;
    st_init(&st);

    if (start < 0 || start >= g->V) return;

    st_push(&st, start);
    visited[start] = 1;

    printf("DFS depuis %s:\n", usernames ? usernames[start] : "start");
    if (usernames)
        printf("  Visite %s\n", usernames[start]);
    else
        printf("  Visite %d\n", start);

    while (!st_empty(&st)) {
        int u = st_peek(&st);
        AdjNode *p = g->head[u];

        // chercher un voisin non visité
        while (p && visited[p->v]) {
            p = p->next;
        }

        if (!p) {
            st_pop(&st); // backtrack
        } else {
            int v = p->v;
            visited[v] = 1;
            if (usernames)
                printf("  Visite %s\n", usernames[v]);
            else
                printf("  Visite %d\n", v);
            st_push(&st, v);
        }
    }
}

/* ========== Construction du graphe d'attaque depuis les logs ========== */
/* records : tableau de LoginRecord (struct LoginRecord définie dans records.h)
   n       : nombre de tentatives
   get_user_index(username) : fonction qui donne l'indice [0..V-1] de l'utilisateur */

struct LoginRecord {
    char username[32];
    char ip[32];
    int status;
    long timestamp;
};

void build_attack_graph(struct LoginRecord *records, int n, Graph *g,
                        int (*get_user_index)(const char *username)) {
    // Pour chaque paire de tentatives, si même IP et users différents -> arête
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(records[i].ip, records[j].ip) == 0 &&
                strcmp(records[i].username, records[j].username) != 0) {

                int u = get_user_index(records[i].username);
                int v = get_user_index(records[j].username);
                if (u >= 0 && v >= 0 && u != v) {
                    graph_add_undirected(g, u, v);
                }
            }
        }
    }
}
