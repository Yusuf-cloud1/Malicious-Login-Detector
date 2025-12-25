#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "TACHE2/records.h"
#include "TACHE2/sorting.h"
#include "TACHE3/stack_detector.h"
#include "TACHE3/tree_classifier.h"
#include "TACHE4/blacklist.h"
#include "TACHE4/queue_sim.h"

#define MAX_USERS 100

// ===== Fonctions utilitaires =====

// Lit logins.csv dans un RecordArray
int load_csv(const char *filename, RecordArray *ra) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        return 0;
    }

    char line[256];
    // sauter l'en-tête
    if (!fgets(line, sizeof(line), f)) {
        fclose(f);
        return 0;
    }

    while (fgets(line, sizeof(line), f)) {
        LoginRecord rec;
        char status_str[16], ts_str[32];

        // username;ip;status;timestamp
        if (sscanf(line, "%31[^;];%31[^;];%15[^;];%31s",
                   rec.username, rec.ip, status_str, ts_str) == 4) {
            rec.status = atoi(status_str);
            rec.timestamp = atol(ts_str);
            ra_push_back(ra, rec);
        }
    }

    fclose(f);
    return 1;
}

// retourne l'indice d'un username dans stats[] ou -1
int get_user_index_from_stats(const char *username, UserStats stats[], int n) {
    for (int i = 0; i < n; i++) {
        if (strcmp(stats[i].username, username) == 0)
            return i;
    }
    return -1;
}

// wrapper pour build_user_stacks (utilise des variables globales)
static UserStats *g_stats = NULL;
static int g_nb_users = 0;

int get_user_index_func(const char *username) {
    return get_user_index_from_stats(username, g_stats, g_nb_users);
}

// ===== main =====

int main(void) {
    printf("=== Malicious Login Detector ===\n");

    /* 1) Charger les logs */
    RecordArray ra;
    ra_init(&ra, 16);
    if (!load_csv("C:\\Users\\V\\Desktop\\MaliciousLoginDetector\\logins.csv", &ra)) {

        fprintf(stderr, "Erreur de lecture de logins.csv\n");
        return 1;
    }
    printf("Logs charges: %d lignes.\n", ra.size);

    /* 2) Construire les stats par utilisateur */
    UserStats stats[MAX_USERS];
    int nb_users = build_user_stats(&ra, stats, MAX_USERS);
    printf("Utilisateurs uniques: %d\n", nb_users);
    print_user_stats(stats, nb_users);

    /* 3) Détection par pile: k echecs consecutifs */
    Stack userStacks[MAX_USERS];
    int suspicious_flags[MAX_USERS];

    // initialiser les globals pour le wrapper
    g_stats = stats;
    g_nb_users = nb_users;

    build_user_stacks(&ra, userStacks, nb_users, get_user_index_func);
    update_suspicious_users(userStacks, nb_users, 3, suspicious_flags);

    /* 4) Arbre de classification */
    TreeNode *root = build_classification_tree();
    const char *labels[MAX_USERS];
    classify_all_users(root, stats, nb_users, labels);

    printf("\nClassification des utilisateurs :\n");
    for (int i = 0; i < nb_users; i++) {
        printf(" - %s : failed=%d, suspicious_stack=%d, label=%s\n",
               stats[i].username,
               stats[i].failed_count,
               suspicious_flags[i],
               labels[i]);
    }

    /* 5) Blacklist (exemple : IP 8.8.8.8 et 3.3.3.3) */
    Blacklist bl;
    bl_init(&bl);
    bl_add(&bl, "8.8.8.8");
    bl_add(&bl, "3.3.3.3");
    bl_sort(&bl);

    printf("\nBlacklist IP :\n");
    bl_print(&bl);

    /* 6) Simulation de file/priorite pour toutes les requetes */
    Queue high, normal;
    q_init(&high);
    q_init(&normal);

    for (int i = 0; i < ra.size; i++) {
        LoginRecord rec = ra.data[i];
        LoginRequest req;

        strncpy(req.username, rec.username, MAX_USER_LEN);
        req.username[MAX_USER_LEN - 1] = '\0';
        strncpy(req.ip, rec.ip, MAX_IP_LEN);
        req.ip[MAX_IP_LEN - 1] = '\0';
        req.status = rec.status;
        req.timestamp = rec.timestamp;

        int risk = 0;
        int uidx = get_user_index_from_stats(rec.username, stats, nb_users);
        if (uidx >= 0 &&
            (strcmp(labels[uidx], "Attack") == 0 || suspicious_flags[uidx])) {
            risk = 1;
        }
        if (bl_binary_search(&bl, rec.ip) >= 0) {
            risk = 1;
        }
        req.risk_level = risk;

        pq_enqueue(&high, &normal, req);
    }

    printf("\nOrdre de traitement des requetes (priority queue) :\n");
    LoginRequest out;
    while (pq_dequeue(&high, &normal, &out)) {
        printf(" user=%s, ip=%s, status=%d, risk=%d\n",
               out.username, out.ip, out.status, out.risk_level);
    }

    /* 7) Nettoyage */
    free_tree(root);
    ra_free(&ra);

    return 0;
}
