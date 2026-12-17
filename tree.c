#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

static ZoneNode* createZoneNode(int zoneId, const char* zoneName) {
    ZoneNode* node = (ZoneNode*)malloc(sizeof(ZoneNode));
    if (node == NULL) {
        return NULL;
    }
    node->zoneId = zoneId;
    strncpy(node->zoneName, zoneName, sizeof(node->zoneName) - 1);
    node->zoneName[sizeof(node->zoneName) - 1] = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

ZoneNode* insertZone(ZoneNode* root, int zoneId, const char* zoneName, int* inserted) {
    if (root == NULL) {
        ZoneNode* node = createZoneNode(zoneId, zoneName);
        if (inserted != NULL) {
            *inserted = (node != NULL) ? 1 : 0;
        }
        return node;
    }

    if (zoneId < root->zoneId) {
        root->left = insertZone(root->left, zoneId, zoneName, inserted);
    } else if (zoneId > root->zoneId) {
        root->right = insertZone(root->right, zoneId, zoneName, inserted);
    } else {
        /* Duplicate Zone ID is not allowed in the BST */
        if (inserted != NULL) {
            *inserted = 0;
        }
    }

    return root;
}

ZoneNode* searchZone(ZoneNode* root, int zoneId) {
    ZoneNode* current = root;
    while (current != NULL) {
        if (zoneId == current->zoneId) {
            return current;
        } else if (zoneId < current->zoneId) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

void inorderZones(const ZoneNode* root) {
    if (root == NULL) {
        return;
    }
    inorderZones(root->left);
    printf("  Zone ID: %-6d | Name: %s\n", root->zoneId, root->zoneName);
    inorderZones(root->right);
}

void freeZones(ZoneNode* root) {
    if (root == NULL) {
        return;
    }
    freeZones(root->left);
    freeZones(root->right);
    free(root);
}
