#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <cmath>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// ==========================================
// ЧАСТЬ 1. AVL-ДЕРЕВО (Вариант 11)
// Обязательные: вставка, балансировка, поиск, удаление
// Доп. задание: проверка сбалансированности
// ==========================================

struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* node) const {
    if (node != nullptr) {
        return node->height;
    } else {
        return 0;
    }
}

    int balanceFactor(AVLNode* node) const {
        if (!node) return 0;
        return height(node->left) - height(node->right);
    }

    void updateHeight(AVLNode* node) {
        if (!node) return;
        node->height = 1 + max(height(node->left), height(node->right));
    }

    // Малый правый поворот (LL)
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* t2 = x->right;

        x->right = y;
        y->left = t2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Малый левый поворот (RR)
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* t2 = y->left;

        y->left = x;
        x->right = t2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Балансировка узла после вставки или удаления
    AVLNode* balance(AVLNode* node) {
        if (!node) return nullptr;

        updateHeight(node);
        int bf = balanceFactor(node);

        // Левое поддерево перевешивает
        if (bf > 1) {
            if (balanceFactor(node->left) < 0) {
                // Большой левый-правый поворот (LR)
                node->left = leftRotate(node->left);
            }
            return rightRotate(node);
        }

        // Правое поддерево перевешивает
        if (bf < -1) {
            if (balanceFactor(node->right) > 0) {
                // Большой правый-левый поворот (RL)
                node->right = rightRotate(node->right);
            }
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* insertNode(AVLNode* node, int key) {
        if (!node) return new AVLNode(key);

        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        } else {
            return node; // Дубликаты игнорируются
        }

        return balance(node);
    }

    AVLNode* minValueNode(AVLNode* node) const {
        AVLNode* current = node;
        while (current && current->left) {
            current = current->left;
        }
        return current;
    }

    AVLNode* removeNode(AVLNode* node, int key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = removeNode(node->left, key);
        } else if (key > node->key) {
            node->right = removeNode(node->right, key);
        } else {
            // Узел найден: 0, 1 или 2 потомка
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp; // Копируем содержимое единственного потомка
                }
                delete temp;
            } else {
                // Два потомка: берём наименьший ключ из правого поддерева
                AVLNode* temp = minValueNode(node->right);
                node->key = temp->key;
                node->right = removeNode(node->right, temp->key);
            }
        }

        if (!node) return nullptr;
        return balance(node);
    }

    bool searchNode(AVLNode* node, int key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

    // Рекурсивная проверка корректности баланса и высот каждого узла
    bool checkBalanced(AVLNode* node) const {
        if (!node) return true;

        int bf = balanceFactor(node);
        if (abs(bf) > 1) return false;

        int expectedHeight = 1 + max(height(node->left), height(node->right));
        if (node->height != expectedHeight) return false;

        return checkBalanced(node->left) && checkBalanced(node->right);
    }

    void destroy(AVLNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insertNode(root, key); }
    void remove(int key) { root = removeNode(root, key); }
    bool search(int key) const { return searchNode(root, key); }
    bool isBalanced() const { return checkBalanced(root); }
};

// ==========================================
// ОБЫЧНОЕ BST ДЛЯ СРАВНЕНИЯ В ЧАСТИ 3
// ==========================================

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    explicit BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BSTree {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int key) {
        if (!node) return new BSTNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    bool searchNode(BSTNode* node, int key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BSTree() : root(nullptr) {}
    ~BSTree() { destroy(root); }

    void insert(int key) { root = insertNode(root, key); }
    bool search(int key) const { return searchNode(root, key); }
};

// ==========================================
// ЧАСТЬ 2. ПРЕФИКСНОЕ ДЕРЕВО (Trie, Вариант 11)
// Алфавит: 'a'-'z' (0..25) и '0'-'9' (26..35)
// ==========================================

class Trie {
private:
    static constexpr int ALPHABET_SIZE = 36;

    struct TrieNode {
        TrieNode* children[ALPHABET_SIZE];
        bool isEndOfWord;

        TrieNode() : isEndOfWord(false) {
            for (int i = 0; i < ALPHABET_SIZE; ++i) {
                children[i] = nullptr;
            }
        }
    };

    TrieNode* root;

    // Преобразует символ ('a'-'z' или '0'-'9') в индекс 0..35; возвращает -1 при недопустимом символе
    int charToIndex(char ch) const {
        if (ch >= 'a' && ch <= 'z') return ch - 'a';
        if (ch >= '0' && ch <= '9') return 26 + (ch - '0');
        return -1;
    }

    void destroy(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            destroy(node->children[i]);
        }
        delete node;
    }

public:
    Trie() : root(new TrieNode()) {}
    ~Trie() { destroy(root); }

    bool insert(const string& word) {
        if (word.empty()) return false;
        TrieNode* current = root;
        for (char ch : word) {
            int idx = charToIndex(ch);
            if (idx == -1) return false; // Неподдерживаемый символ
            if (!current->children[idx]) {
                current->children[idx] = new TrieNode();
            }
            current = current->children[idx];
        }
        current->isEndOfWord = true;
        return true;
    }

    bool search(const string& word) const {
        if (word.empty()) return false;
        TrieNode* current = root;
        for (char ch : word) {
            int idx = charToIndex(ch);
            if (idx == -1 || !current->children[idx]) return false;
            current = current->children[idx];
        }
        return current->isEndOfWord;
    }

    bool startsWith(const string& prefix) const {
        if (prefix.empty()) return false;
        TrieNode* current = root;
        for (char ch : prefix) {
            int idx = charToIndex(ch);
            if (idx == -1 || !current->children[idx]) return false;
            current = current->children[idx];
        }
        return true;
    }
};

// ==========================================
// ЧАСТЬ 3. СРАВНИТЕЛЬНЫЙ АНАЛИЗ BST И AVL
// ==========================================

struct BenchmarkResult {
    double bstInsertMs;
    double bstSearchMs;
    double avlInsertMs;
    double avlSearchMs;
};

BenchmarkResult runBenchmark(const vector<int>& data, const vector<int>& queries) {
    BSTree bst;
    AVLTree avl;

    auto t0 = high_resolution_clock::now();
    for (int x : data) bst.insert(x);
    auto t1 = high_resolution_clock::now();

    volatile bool sink = false;
    for (int q : queries) sink = sink ^ bst.search(q);
    auto t2 = high_resolution_clock::now();

    for (int x : data) avl.insert(x);
    auto t3 = high_resolution_clock::now();

    for (int q : queries) sink = sink ^ avl.search(q);
    auto t4 = high_resolution_clock::now();

    (void)sink;

    return {
        duration<double, milli>(t1 - t0).count(),
        duration<double, milli>(t2 - t1).count(),
        duration<double, milli>(t3 - t2).count(),
        duration<double, milli>(t4 - t3).count()
    };
}

int main() {
    // 1. Проверка AVL-дерева и метода isBalanced()
    AVLTree avl;
    for (int x : {50, 25, 75, 10, 30, 60, 90, 5, 15}) {
        avl.insert(x);
    }
    cout << "AVL after inserts isBalanced: " << (avl.isBalanced() ? "YES" : "NO") << "\n";
    cout << "AVL search(30): " << (avl.search(30) ? "found" : "not found") << "\n";

    avl.remove(75);
    avl.remove(50);
    cout << "AVL after removals isBalanced: " << (avl.isBalanced() ? "YES" : "NO") << "\n";
    cout << "AVL search(50): " << (avl.search(50) ? "found" : "not found") << "\n\n";

    // 2. Проверка Trie с буквами a-z и цифрами 0-9
    Trie trie;
    trie.insert("user42");
    trie.insert("user100");
    trie.insert("admin");
    trie.insert("v2");

    cout << "Trie search(\"user42\"): " << trie.search("user42") << "\n";
    cout << "Trie search(\"user4\"): " << trie.search("user4") << "\n";
    cout << "Trie startsWith(\"user\"): " << trie.startsWith("user") << "\n";
    cout << "Trie startsWith(\"v2\"): " << trie.startsWith("v2") << "\n";
    cout << "Trie startsWith(\"99\"): " << trie.startsWith("99") << "\n\n";

    // 3. Сравнение BST vs AVL для N = 1000, 5000, 10000
    vector<int> sizes = {1000, 5000, 10000};
    mt19937 rng(42);

    cout << fixed << setprecision(3);
    cout << "N\t| Mode   | BST Ins (ms) | BST Srch (ms) | AVL Ins (ms) | AVL Srch (ms)\n";
    cout << "--------+--------+--------------+---------------+--------------+--------------\n";

    for (int n : sizes) {
        // Случайные данные
        vector<int> randomData(n);
        for (int i = 0; i < n; ++i) randomData[i] = i;
        shuffle(randomData.begin(), randomData.end(), rng);

        vector<int> randomQueries = randomData;
        shuffle(randomQueries.begin(), randomQueries.end(), rng);

        auto rRes = runBenchmark(randomData, randomQueries);
        cout << setw(7) << n << " | random | "
             << setw(12) << rRes.bstInsertMs << " | "
             << setw(13) << rRes.bstSearchMs << " | "
             << setw(12) << rRes.avlInsertMs << " | "
             << setw(12) << rRes.avlSearchMs << "\n";

        // Отсортированные данные (худший случай для BST)
        vector<int> sortedData(n);
        for (int i = 0; i < n; ++i) sortedData[i] = i;

        auto sRes = runBenchmark(sortedData, randomQueries);
        cout << setw(7) << n << " | sorted | "
             << setw(12) << sRes.bstInsertMs << " | "
             << setw(13) << sRes.bstSearchMs << " | "
             << setw(12) << sRes.avlInsertMs << " | "
             << setw(12) << sRes.avlSearchMs << "\n";
    }

    return 0;
}