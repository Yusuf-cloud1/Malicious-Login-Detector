#include <stdio.h>
#include <stdlib.h>
#include "tree_classifier.h"

/* ========== Construction de l'arbre ========== */

TreeNode *build_classification_tree() {
    // racine : seuil = 3
    TreeNode *root = (TreeNode *)malloc(sizeof(TreeNode));
    TreeNode *normal = (TreeNode *)malloc(sizeof(TreeNode));
    TreeNode *middle = (TreeNode *)malloc(sizeof(TreeNode));
    TreeNode *suspicious = (TreeNode *)malloc(sizeof(TreeNode));
    TreeNode *attack = (TreeNode *)malloc(sizeof(TreeNode));

    if (!root || !normal || !middle || !suspicious || !attack) {
        fprintf(stderr, "Erreur d'allocation memoire dans build_classification_tree\n");
        exit(EXIT_FAILURE);
    }

    // Feuille "Normal"
    normal->threshold = 0;
    normal->left = normal->right = NULL;
    normal->label = "Normal";

    // Feuille "Suspicious"
    suspicious->threshold = 0;
    suspicious->left = suspicious->right = NULL;
    suspicious->label = "Suspicious";

    // Feuille "Attack"
    attack->threshold = 0;
    attack->left = attack->right = NULL;
    attack->label = "Attack";

    // Noeud milieu (entre 3 et 10)
    middle->threshold = 10;
    middle->label = NULL;
    middle->left = suspicious;  // <10
    middle->right = attack;     // >=10

    // Racine
    root->threshold = 3;
    root->label = NULL;
    root->left = normal;  // <3
    root->right = middle; // >=3

    return root;
}

/* ========== Classification d'un utilisateur ========== */

const char *classify_user(TreeNode *root, int failed_count) {
    TreeNode *cur = root;
    while (cur) {
        if (cur->label != NULL) {
            return cur->label;   // feuille
        }
        if (failed_count < cur->threshold) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return "Unknown";
}

/* ========== Classification de tous les utilisateurs ========== */

void classify_all_users(TreeNode *root,
                        UserStats stats[],
                        int n,
                        const char *labels[]) {
    for (int i = 0; i < n; i++) {
        labels[i] = classify_user(root, stats[i].failed_count);
    }
}

/* ========== Libération de l'arbre ========== */

void free_tree(TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

/* ========== Petit main de test (optionnel) ========== */
/*
int main(void) {
    UserStats stats[3] = {
        {"alice", 1},
        {"bob", 5},
        {"charlie", 15}
    };

    TreeNode *root = build_classification_tree();
    const char *labels[3];

    classify_all_users(root, stats, 3, labels);

    for (int i = 0; i < 3; i++) {
        printf("%s : failed=%d -> %s\n",
               stats[i].username, stats[i].failed_count, labels[i]);
    }

    free_tree(root);
    return 0;
}
*/
