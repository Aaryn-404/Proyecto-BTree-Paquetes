#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
struct Package {
    int trackingNumber;
    string status;
};

struct BTreeNode {
    Package* packages;
    BTreeNode** C;
    int t;
    int n;
    bool leaf;
};

BTreeNode* createNode(int t, bool leaf) {
    BTreeNode* newNode = new BTreeNode;
    newNode->t = t;
    newNode->leaf = leaf;
    newNode->packages = new Package[2 * t - 1];
    newNode->C = new BTreeNode * [2 * t];
    newNode->n = 0;
    return newNode;
}

void printTree(BTreeNode* node, int level) {
    if (node == nullptr) return;
    for (int i = 0; i < level * 4; i++) { 
        cout << " "; 
    }
    cout << "[ ";
    for (int i = 0; i < node->n; i++) {
        cout << node->packages[i].trackingNumber << "(" << node->packages[i].status << ") ";
    }
    cout << "]" << endl;
    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++) {
            printTree(node->C[i], level + 1);
        }
    }
}

void splitChild(BTreeNode* parent, int i, int t) {
    BTreeNode* fullChild = parent->C[i];
    BTreeNode* newChild = createNode(t, fullChild->leaf);
    newChild->n = t - 1;
    for (int j = 0; j < t - 1; j++) {
        newChild->packages[j] = fullChild->packages[j + t];
    }
    if (!fullChild->leaf) {
        for (int j = 0; j < t; j++)
            newChild->C[j] = fullChild->C[j + t];
    }

    fullChild->n = t - 1;

    for (int j = parent->n; j > i; j--) {
        parent->C[j + 1] = parent->C[j];
    }
    parent->C[i + 1] = newChild;

    for (int j = parent->n - 1; j >= i; j--) {
        parent->packages[j + 1] = parent->packages[j];
    }
    parent->packages[i] = fullChild->packages[t - 1];
    parent->n++;
}

void insertNonFull(BTreeNode* node, Package pkg, int t) {
    int i = node->n - 1;
    if (node->leaf) {
        while (i >= 0 && node->packages[i].trackingNumber > pkg.trackingNumber) {
            node->packages[i + 1] = node->packages[i];
            i--;
        }
        node->packages[i + 1] = pkg;
        node->n++;
    }
    else {
        while (i >= 0 && node->packages[i].trackingNumber > pkg.trackingNumber) {
            i--;
        }
        if (node->C[i + 1]->n == 2 * t - 1) {
            splitChild(node, i + 1, t);
            if (node->packages[i + 1].trackingNumber < pkg.trackingNumber)
                i++;
        }
        insertNonFull(node->C[i + 1], pkg, t);
    }
}

void insert(BTreeNode** root, Package pkg, int t) {
    if (*root == nullptr) {
        *root = createNode(t, true);
        (*root)->packages[0] = pkg;
        (*root)->n = 1;
    }
    else {
        if ((*root)->n == 2 * t - 1) {
            BTreeNode* newRoot = createNode(t, false);
            newRoot->C[0] = *root;
            splitChild(newRoot, 0, t);
            int i = 0;
            if (newRoot->packages[0].trackingNumber < pkg.trackingNumber) {
                 i++;
              }
            insertNonFull(newRoot->C[i], pkg, t);
            *root = newRoot;
        }
        else {
            insertNonFull(*root, pkg, t);
        }
    }
}

BTreeNode* search(BTreeNode* node, int trackingNum, int& pos) {
    int i = 0;
    while (i < node->n && trackingNum > node->packages[i].trackingNumber) {
        i++;
    }
    if (i < node->n && trackingNum == node->packages[i].trackingNumber) {
        pos = i;
        return node;
    }

    if (node->leaf) {
        return nullptr;
    }
    return search(node->C[i], trackingNum, pos);
}

void getAllTrackingNumbers(BTreeNode* node, int* arr, int& index) {
    if (node == nullptr) return;

    int i;
    for (i = 0; i < node->n; i++) {
        if (!node->leaf)
            getAllTrackingNumbers(node->C[i], arr, index);
        arr[index++] = node->packages[i].trackingNumber;
    }
    if (!node->leaf) {
        getAllTrackingNumbers(node->C[i], arr, index);
    }
}

int countPackages(BTreeNode* node) {
    if (node == nullptr) return 0;

    int count = node->n;
    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++)
            count += countPackages(node->C[i]);
    }
    return count;
}

void updatePackage(BTreeNode* root, int trackingNum, string newStatus) {
    int pos;
    BTreeNode* found = search(root, trackingNum, pos);
    if (found != nullptr) {
        found->packages[pos].status = newStatus;
    }
}


void simpleDelete(BTreeNode** root, int trackingNum, int t) {
    if (*root == nullptr) return;
    int allPackages[1000];
    int count = 0;
    getAllTrackingNumbers(*root, allPackages, count);

    Package temp[1000];
    int newCount = 0;

    for (int i = 0; i < count; i++) {
        if (allPackages[i] != trackingNum) {
            int pos;
            BTreeNode* found = search(*root, allPackages[i], pos);
            if (found != nullptr) {
                temp[newCount] = found->packages[pos];
                newCount++;
            }
        }
    }
    *root = nullptr;
    for (int i = 0; i < newCount; i++) {
        insert(root, temp[i], t);
    }
}
int main() {
    srand(time(0));
    BTreeNode* root = nullptr;
    int t = 3;
    int operationCount = 10;

    cout << "=== Paquetes ===" << endl;
    for (int op = 1; op <= operationCount; op++) {
        int totalPkgs = countPackages(root);
        int operation = rand() % 3;
        if (totalPkgs == 0)
            operation = 0;

        cout << "Operacion " << op << ": ";

        if (operation == 0) {
            int trackingNum = 1000 + rand() % 9000;
            Package newPkg;
            newPkg.trackingNumber = trackingNum;
            newPkg.status = "pendiente";
            insert(&root, newPkg, t);
            cout << "Insertando " << trackingNum << " (pendiente)" << endl;

        }
        else if (operation == 1 && totalPkgs > 0) {
            int arr[1000];
            int index = 0;
            getAllTrackingNumbers(root, arr, index);
            int randomIdx = rand() % totalPkgs;
            int trackingToDelete = arr[randomIdx];

            simpleDelete(&root, trackingToDelete, t);
            cout << "Borrando " << trackingToDelete << endl;

        }
        else if (operation == 2 && totalPkgs > 0) {
            int arr[1000];
            int index = 0;
            getAllTrackingNumbers(root, arr, index);
            int randomIdx = rand() % totalPkgs;
            int trackingToUpdate = arr[randomIdx];

            updatePackage(root, trackingToUpdate, "procesado");
            cout << "Actualizando " << trackingToUpdate << " a procesado" << endl;
        }

        cout << "arbol:" << endl;
        if (root == nullptr) {
            cout << "    [ ]" << endl;
        }
        else {
            printTree(root, 1);
        }
        cout << endl;
    }

    cout << endl;
    cout << "arbol final tiene " << countPackages(root) << " paquetes" << endl;

    return 0;
}