#include <stdio.h>
#include <string.h>
#include "blacklist.h"

/* ========== Fonctions de base ========== */

void bl_init(Blacklist *bl) {
    bl->size = 0;
}

void bl_add(Blacklist *bl, const char *entry) {
    if (bl->size >= MAX_BLACKLIST) {
        fprintf(stderr, "Blacklist pleine, impossible d'ajouter %s\n", entry);
        return;
    }
    strncpy(bl->entries[bl->size], entry, MAX_IP_LEN - 1);
    bl->entries[bl->size][MAX_IP_LEN - 1] = '\0';
    bl->size++;
}

void bl_print(const Blacklist *bl) {
    printf("Blacklist (size=%d):\n", bl->size);
    for (int i = 0; i < bl->size; i++) {
        printf("  %d: %s\n", i, bl->entries[i]);
    }
}

/* ========== Recherche linéaire ========== */

int bl_linear_search(const Blacklist *bl, const char *target) {
    for (int i = 0; i < bl->size; i++) {
        if (strcmp(bl->entries[i], target) == 0) {
            return i; // trouvé
        }
    }
    return -1; // pas trouvé
}

/* ========== Tri (insertion sort simple) ========== */

void bl_sort(Blacklist *bl) {
    for (int i = 1; i < bl->size; i++) {
        char key[MAX_IP_LEN];
        strncpy(key, bl->entries[i], MAX_IP_LEN);
        int j = i - 1;
        while (j >= 0 && strcmp(bl->entries[j], key) > 0) {
            strncpy(bl->entries[j + 1], bl->entries[j], MAX_IP_LEN);
            j--;
        }
        strncpy(bl->entries[j + 1], key, MAX_IP_LEN);
    }
}

/* ========== Recherche binaire ========== */

int bl_binary_search(const Blacklist *bl, const char *target) {
    int left = 0;
    int right = bl->size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(target, bl->entries[mid]);
        if (cmp == 0) {
            return mid; // trouvé
        } else if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return -1; // pas trouvé
}

/* ========== Petit main de test (optionnel) ========== */
/*
int main(void) {
    Blacklist bl;
    bl_init(&bl);

    bl_add(&bl, "10.0.0.1");
    bl_add(&bl, "192.168.1.5");
    bl_add(&bl, "8.8.8.8");

    bl_print(&bl);

    printf("Linear search 8.8.8.8 -> %d\n", bl_linear_search(&bl, "8.8.8.8"));
    printf("Linear search 1.1.1.1 -> %d\n", bl_linear_search(&bl, "1.1.1.1"));

    bl_sort(&bl);
    printf("Apres tri:\n");
    bl_print(&bl);

    printf("Binary search 8.8.8.8 -> %d\n", bl_binary_search(&bl, "8.8.8.8"));
    printf("Binary search 1.1.1.1 -> %d\n", bl_binary_search(&bl, "1.1.1.1"));

    return 0;
}
*/
