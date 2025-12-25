#ifndef TREE_CLASSIFIER_H
#define TREE_CLASSIFIER_H

#include "sorting.h"   // pour UserStats

// Noeud de l'arbre de classification
typedef struct TreeNode {
    int threshold;           // seuil sur failed_count
    const char *label;       // "Normal", "Suspicious", "Attack" pour les feuilles, NULL pour noeud interne
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// Construit l'arbre de classification
TreeNode *build_classification_tree(void);

// Classe un utilisateur selon son failed_count
const char *classify_user(TreeNode *root, int failed_count);

// Classe tous les utilisateurs du tableau stats
void classify_all_users(TreeNode *root,
                        UserStats stats[],
                        int n,
                        const char *labels[]);

// Libère toute la mémoire de l'arbre
void free_tree(TreeNode *root);

#endif
