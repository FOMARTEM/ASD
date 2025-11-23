#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Структура для узла бинарного дерева
typedef struct BSTNode {
    int data;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

// Структура для узла красно-черного дерева
typedef struct RBNode {
    int data;
    bool isRed; // true - красный, false - черный
    struct RBNode* left;
    struct RBNode* right;
    struct RBNode* parent;
} RBNode;

// Структура для красно-черного дерева
typedef struct RBTree {
    RBNode* root;
    RBNode* nil; // Sentinel node
} RBTree;

// Функции для бинарного дерева 
BSTNode* createBSTNode(int data) {
    BSTNode* newNode = (BSTNode*)malloc(sizeof(BSTNode));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

BSTNode* insertBST(BSTNode* root, int data) {
    if (root == NULL) {
        return createBSTNode(data);
    }
    
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    }
    
    return root;
}

void inorderBST(BSTNode* root) {
    if (root != NULL) {
        inorderBST(root->left);
        printf("%d ", root->data);
        inorderBST(root->right);
    }
}

// Функции для красно-черного дерева
RBTree* createRBTree() {
    RBTree* tree = (RBTree*)malloc(sizeof(RBTree));
    tree->nil = (RBNode*)malloc(sizeof(RBNode));
    tree->nil->isRed = false;
    tree->nil->left = tree->nil->right = tree->nil->parent = tree->nil;
    tree->root = tree->nil;
    return tree;
}

RBNode* createRBNode(RBTree* tree, int data) {
    RBNode* newNode = (RBNode*)malloc(sizeof(RBNode));
    newNode->data = data;
    newNode->isRed = true;
    newNode->left = newNode->right = newNode->parent = tree->nil;
    return newNode;
}

void leftRotate(RBTree* tree, RBNode* x) {
    RBNode* y = x->right;
    x->right = y->left;
    
    if (y->left != tree->nil) {
        y->left->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == tree->nil) {
        tree->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    
    y->left = x;
    x->parent = y;
}

void rightRotate(RBTree* tree, RBNode* y) {
    RBNode* x = y->left;
    y->left = x->right;
    
    if (x->right != tree->nil) {
        x->right->parent = y;
    }
    
    x->parent = y->parent;
    
    if (y->parent == tree->nil) {
        tree->root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    
    x->right = y;
    y->parent = x;
}

void rbInsertFixup(RBTree* tree, RBNode* z) {
    while (z->parent->isRed) {
        if (z->parent == z->parent->parent->left) {
            RBNode* y = z->parent->parent->right;
            if (y->isRed) {
                z->parent->isRed = false;
                y->isRed = false;
                z->parent->parent->isRed = true;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(tree, z);
                }
                z->parent->isRed = false;
                z->parent->parent->isRed = true;
                rightRotate(tree, z->parent->parent);
            }
        } else {
            RBNode* y = z->parent->parent->left;
            if (y->isRed) {
                z->parent->isRed = false;
                y->isRed = false;
                z->parent->parent->isRed = true;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(tree, z);
                }
                z->parent->isRed = false;
                z->parent->parent->isRed = true;
                leftRotate(tree, z->parent->parent);
            }
        }
    }
    tree->root->isRed = false;
}

void insertRB(RBTree* tree, int data) {
    RBNode* z = createRBNode(tree, data);
    RBNode* y = tree->nil;
    RBNode* x = tree->root;
    
    while (x != tree->nil) {
        y = x;
        if (z->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    
    z->parent = y;
    
    if (y == tree->nil) {
        tree->root = z;
    } else if (z->data < y->data) {
        y->left = z;
    } else {
        y->right = z;
    }
    
    rbInsertFixup(tree, z);
}

void inorderRB(RBTree* tree, RBNode* node) {
    if (node != tree->nil) {
        inorderRB(tree, node->left);
        printf("%d(%s) ", node->data, node->isRed ? "R" : "B");
        inorderRB(tree, node->right);
    }
}

// Вспомогательные функции
int calculateSumAndCountBST(BSTNode* root, int* count) {
    if (root == NULL) {
        return 0;
    }
    (*count)++;
    int leftSum = calculateSumAndCountBST(root->left, count);
    int rightSum = calculateSumAndCountBST(root->right, count);
    return root->data + leftSum + rightSum;
}

int calculateSumAndCountRB(RBTree* tree, RBNode* node, int* count) {
    if (node == tree->nil) {
        return 0;
    }
    (*count)++;
    int leftSum = calculateSumAndCountRB(tree, node->left, count);
    int rightSum = calculateSumAndCountRB(tree, node->right, count);
    return node->data + leftSum + rightSum;
}

double calculateAverageBST(BSTNode* root) {
    int count = 0;
    int sum = calculateSumAndCountBST(root, &count);
    return count > 0 ? (double)sum / count : 0.0;
}

double calculateAverageRB(RBTree* tree) {
    int count = 0;
    int sum = calculateSumAndCountRB(tree, tree->root, &count);
    return count > 0 ? (double)sum / count : 0.0;
}

// Функции удаления элементов меньше среднего
BSTNode* removeLessThanAverageBST(BSTNode* root, double average) {
    if (root == NULL) {
        return NULL;
    }
    
    // Сначала обрабатываем потомков
    root->left = removeLessThanAverageBST(root->left, average);
    root->right = removeLessThanAverageBST(root->right, average);
    
    // Затем проверяем текущий узел
    if (root->data < average) {
        BSTNode* temp = root;
        
        if (root->left == NULL) {
            root = root->right;
            free(temp);
        } else if (root->right == NULL) {
            root = root->left;
            free(temp);
        } else {
            // Находим минимальный элемент в правом поддереве
            BSTNode* minNode = root->right;
            while (minNode->left != NULL) {
                minNode = minNode->left;
            }
            
            root->data = minNode->data;
            root->right = removeLessThanAverageBST(root->right, average);
        }
    }
    
    return root;
}

RBNode* findMinRB(RBTree* tree, RBNode* node) {
    while (node->left != tree->nil) {
        node = node->left;
    }
    return node;
}

RBNode* rbTransplant(RBTree* tree, RBNode* u, RBNode* v) {
    if (u->parent == tree->nil) {
        tree->root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    v->parent = u->parent;
    return v;
}

void rbDeleteFixup(RBTree* tree, RBNode* x) {
    while (x != tree->root && !x->isRed) {
        if (x == x->parent->left) {
            RBNode* w = x->parent->right;
            if (w->isRed) {
                w->isRed = false;
                x->parent->isRed = true;
                leftRotate(tree, x->parent);
                w = x->parent->right;
            }
            if (!w->left->isRed && !w->right->isRed) {
                w->isRed = true;
                x = x->parent;
            } else {
                if (!w->right->isRed) {
                    w->left->isRed = false;
                    w->isRed = true;
                    rightRotate(tree, w);
                    w = x->parent->right;
                }
                w->isRed = x->parent->isRed;
                x->parent->isRed = false;
                w->right->isRed = false;
                leftRotate(tree, x->parent);
                x = tree->root;
            }
        } else {
            RBNode* w = x->parent->left;
            if (w->isRed) {
                w->isRed = false;
                x->parent->isRed = true;
                rightRotate(tree, x->parent);
                w = x->parent->left;
            }
            if (!w->right->isRed && !w->left->isRed) {
                w->isRed = true;
                x = x->parent;
            } else {
                if (!w->left->isRed) {
                    w->right->isRed = false;
                    w->isRed = true;
                    leftRotate(tree, w);
                    w = x->parent->left;
                }
                w->isRed = x->parent->isRed;
                x->parent->isRed = false;
                w->left->isRed = false;
                rightRotate(tree, x->parent);
                x = tree->root;
            }
        }
    }
    x->isRed = false;
}

void removeLessThanAverageRB(RBTree* tree, RBNode* node, double average) {
    if (node == tree->nil) {
        return;
    }
    
    // Сначала обрабатываем потомков
    removeLessThanAverageRB(tree, node->left, average);
    removeLessThanAverageRB(tree, node->right, average);
    
    // Затем проверяем текущий узел
    if (node->data < average) {
        RBNode* y = node;
        RBNode* x;
        bool yOriginalColor = y->isRed;
        
        if (node->left == tree->nil) {
            x = node->right;
            rbTransplant(tree, node, node->right);
        } else if (node->right == tree->nil) {
            x = node->left;
            rbTransplant(tree, node, node->left);
        } else {
            y = findMinRB(tree, node->right);
            yOriginalColor = y->isRed;
            x = y->right;
            
            if (y->parent == node) {
                x->parent = y;
            } else {
                rbTransplant(tree, y, y->right);
                y->right = node->right;
                y->right->parent = y;
            }
            
            rbTransplant(tree, node, y);
            y->left = node->left;
            y->left->parent = y;
            y->isRed = node->isRed;
        }
        
        free(node);
        
        if (!yOriginalColor) {
            rbDeleteFixup(tree, x);
        }
    }
}

// Основная функция
int main() {
    clock_t start, end;
    double cpu_time_used_ns;
    srand(time(NULL));
    const int NUM_ELEMENTS = 10000;
    const int MAX_VALUE = 70;

    // Создаем деревья
    BSTNode* bstRoot = NULL;
    RBTree* rbTree = createRBTree();
    
    // Заполняем деревья случайными значениями
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        int value = rand() % (MAX_VALUE + 1);
        bstRoot = insertBST(bstRoot, value);
        insertRB(rbTree, value);
        //printf("%d ", value);
    }
    printf("\n\n");
    
    // Выводим деревья
    printf("Бинарное дерево: ");
    inorderBST(bstRoot);
    printf("\n");
    
    printf("Красно-черное дерево: ");
    inorderRB(rbTree, rbTree->root);
    printf("\n\n");
    
    // Вычисляем средние значения
    double avgBST = calculateAverageBST(bstRoot);
    double avgRB = calculateAverageRB(rbTree);
    
    printf("Среднее арифметическое:\n");
    printf("Бинарное дерево: %.2f\n", avgBST);
    printf("Красно-черное дерево: %.2f\n\n", avgRB);
    
    // Удаляем элементы меньше среднего
    printf("Удаляем элементы меньше среднего арифметического...\n\n");
    
    start = clock();

    bstRoot = removeLessThanAverageBST(bstRoot, avgBST);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;

    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);


    start = clock();

    removeLessThanAverageRB(rbTree, rbTree->root, avgRB);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;

    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    
    // Выводим деревья после удаления
    printf("Бинарное дерево после удаления: ");
    inorderBST(bstRoot);
    printf("\n");
    
    printf("Красно-черное дерево после удаления: ");
    inorderRB(rbTree, rbTree->root);
    printf("\n\n");
    
    // Вычисляем новые средние значения
    double newAvgBST = calculateAverageBST(bstRoot);
    double newAvgRB = calculateAverageRB(rbTree);
    
    return 0;
}
