#ifndef GRAPH_H
#define GRAPH_H

#define MAX_USERS 1000   // à ajuster selon votre projet

// Un nœud de la liste d'adjacence
typedef struct AdjNode {
    int v;                  // index d’un utilisateur voisin
    struct AdjNode *next;
} AdjNode;

// Graphe non orienté : comptes = sommets
typedef struct {
    int V;                  // nombre de sommets (utilisateurs)
    AdjNode *head[MAX_USERS];
} Graph;

// Création / gestion
void graph_init(Graph *g, int V);
void graph_add_undirected(Graph *g, int u, int v);
void graph_print(const Graph *g, const char *usernames[]);

// Parcours
void graph_bfs(const Graph *g, int start, const char *usernames[]);
void graph_dfs(const Graph *g, int start, const char *usernames[]);

// Construction du graphe à partir des logs (à implémenter plus tard)
struct LoginRecord; // déclaration anticipée
void build_attack_graph(struct LoginRecord *records, int n, Graph *g,
                        int (*get_user_index)(const char *username));

#endif
