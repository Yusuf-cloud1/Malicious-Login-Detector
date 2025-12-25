#ifndef BLACKLIST_H
#define BLACKLIST_H

#include "records.h"   // pour MAX_IP_LEN ou MAX_USER_LEN

#define MAX_BLACKLIST 256

// Blacklist de chaînes (IP ou usernames)
typedef struct {
    char entries[MAX_BLACKLIST][MAX_IP_LEN]; // ou MAX_USER_LEN selon l'usage
    int size;
} Blacklist;

// Initialisation
void bl_init(Blacklist *bl);

// Ajout d'une entrée (sans gestion de doublon pour simplifier)
void bl_add(Blacklist *bl, const char *entry);

// Affichage (pour debug)
void bl_print(const Blacklist *bl);

// Recherche linéaire : O(n)
int bl_linear_search(const Blacklist *bl, const char *target);

// Trie la blacklist par ordre alphabétique (insertion sort simple)
void bl_sort(Blacklist *bl);

// Recherche binaire : O(log n), nécessite une liste triée
int bl_binary_search(const Blacklist *bl, const char *target);

#endif
