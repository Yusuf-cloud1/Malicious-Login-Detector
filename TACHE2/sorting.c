#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sorting.h"



/* ========== Construction des stats à partir des logs ========== */

static int find_user_index(UserStats stats[], int n, const char *username) {
    for (int i = 0; i < n; i++) {
        if (strcmp(stats[i].username, username) == 0)
            return i;
    }
    return -1;
}

int build_user_stats(const RecordArray *ra, UserStats stats[], int max_users) {
    int count = 0; // nombre d'utilisateurs déjà dans stats

    for (int i = 0; i < ra->size; i++) {
        LoginRecord rec = ra->data[i];

        int idx = find_user_index(stats, count, rec.username);
        if (idx == -1) {
            // nouvel utilisateur
            if (count >= max_users) {
                printf("Attention: max_users atteint dans build_user_stats\n");
                break;
            }
            strncpy(stats[count].username, rec.username, MAX_USER_LEN - 1);
            stats[count].username[MAX_USER_LEN - 1] = '\0';
            stats[count].failed_count = 0;
            idx = count;
            count++;
        }

        // si échec, on incrémente le compteur
        if (rec.status == 0) {
            stats[idx].failed_count++;
        }
    }

    return count;
}

/* ========== Fonctions utilitaires ========== */

void print_user_stats(UserStats arr[], int n) {
    printf("UserStats (n=%d):\n", n);
    for (int i = 0; i < n; i++) {
        printf("%d: user=%s, failed=%d\n",
               i, arr[i].username, arr[i].failed_count);
    }
}

static void swap(UserStats *a, UserStats *b) {
    UserStats tmp = *a;
    *a = *b;
    *b = tmp;
}

/* ========== Bubble sort ========== */

void bubble_sort(UserStats arr[], int n) {
    // Tri décroissant par failed_count
    int swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].failed_count < arr[j + 1].failed_count) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

/* ========== Insertion sort ========== */

void insertion_sort(UserStats arr[], int n) {
    for (int i = 1; i < n; i++) {
        UserStats key = arr[i];
        int j = i - 1;
        // Tri décroissant
        while (j >= 0 && arr[j].failed_count < key.failed_count) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* ========== Quick sort ========== */

static int partition(UserStats arr[], int left, int right) {
    int pivot = arr[right].failed_count;
    int i = left - 1;

    for (int j = left; j < right; j++) {
        // pour décroissant, on place les plus grands à gauche
        if (arr[j].failed_count >= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[right]);
    return i + 1;
}

void quick_sort(UserStats arr[], int left, int right) {
    if (left < right) {
        int pi = partition(arr, left, right);
        quick_sort(arr, left, pi - 1);
        quick_sort(arr, pi + 1, right);
    }
}

/* ========== Merge sort ========== */

static void merge(UserStats arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    UserStats *L = (UserStats *)malloc(n1 * sizeof(UserStats));
    UserStats *R = (UserStats *)malloc(n2 * sizeof(UserStats));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    // Tri décroissant
    while (i < n1 && j < n2) {
        if (L[i].failed_count >= R[j].failed_count) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }

    free(L);
    free(R);
}

void merge_sort(UserStats arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

/* ========== Petit main de test (optionnel) ========== */
/*
#include "records.h"
int main(void) {
    RecordArray ra;
    ra_init(&ra, 4);

    LoginRecord r1 = {"alice", "1.1.1.1", 0, 123};
    LoginRecord r2 = {"bob",   "2.2.2.2", 0, 124};
    LoginRecord r3 = {"alice", "1.1.1.1", 1, 125};
    LoginRecord r4 = {"charlie", "3.3.3.3", 0, 126};

    ra_push_back(&ra, r1);
    ra_push_back(&ra, r2);
    ra_push_back(&ra, r3);
    ra_push_back(&ra, r4);

    UserStats stats[10];
    int n = build_user_stats(&ra, stats, 10);
    print_user_stats(stats, n);

    quick_sort(stats, 0, n - 1);
    printf("Apres tri (quick_sort):\n");
    print_user_stats(stats, n);

    ra_free(&ra);
    return 0;
}
*/
