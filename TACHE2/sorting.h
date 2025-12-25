#ifndef SORTING_H
#define SORTING_H

#include "records.h"  // pour MAX_USER_LEN

// Statistiques par utilisateur
typedef struct {
    char username[MAX_USER_LEN];
    int failed_count;   // nombre d'échecs
} UserStats;

// Construit un tableau de UserStats à partir des logs
// Retourne le nombre d'utilisateurs uniques trouvés
int build_user_stats(const RecordArray *ra, UserStats stats[], int max_users);

// Tris
void bubble_sort(UserStats arr[], int n);
void insertion_sort(UserStats arr[], int n);
void quick_sort(UserStats arr[], int left, int right);
void merge_sort(UserStats arr[], int left, int right);

// Affiche un tableau de UserStats (pour tests)
void print_user_stats(UserStats arr[], int n);

#endif
