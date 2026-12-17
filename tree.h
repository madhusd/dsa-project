#ifndef TREE_H
#define TREE_H

/*
 * ZoneNode represents a geographical zone stored in a Binary Search Tree (BST).
 * Left subtree contains Zone IDs smaller than current node's zoneId.
 * Right subtree contains Zone IDs larger than current node's zoneId.
 */
typedef struct ZoneNode {
    int zoneId;
    char zoneName[50];
    struct ZoneNode* left;
    struct ZoneNode* right;
} ZoneNode;

/* Inserts a new geographical zone into the BST */
ZoneNode* insertZone(ZoneNode* root, int zoneId, const char* zoneName, int* inserted);

/* Searches for a zone ID in the BST; returns node pointer or NULL if not found */
ZoneNode* searchZone(ZoneNode* root, int zoneId);

/* Prints all zones in sorted (ascending) order using Inorder Traversal */
void inorderZones(const ZoneNode* root);

/* Frees all dynamically allocated BST nodes */
void freeZones(ZoneNode* root);

#endif
