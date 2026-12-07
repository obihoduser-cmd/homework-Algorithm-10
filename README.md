# Лабораторная работа №10
Дисциплина: Алгоритмы и Структура Данных
Выполнил: Ибрагимов Магомед Абдуллаевич
Группа: ПИЖ-б-о-25-2

Тема: AVL-дерево. Префиксное дерево (Trie)
Цель работы:
1. Реализовать самобалансирующееся AVL-дерево с операциями
вставки, удаления и поиска
2. Освоить механизмы балансировки: малые и большие повороты
(правый, левый, правый-левый, левый-правый)
3. Изучить структуру данных «префиксное дерево» (Trie) для
эффективного хранения и поиска строк
4. Реализовать операции вставки, поиска и удаления в Trie
5. Сравнить производительность AVL-дерева, BST и Trie для
различных типов данных
<br>
<img width="575" height="75" alt="image" src="https://github.com/user-attachments/assets/57c55113-7c47-426e-b461-a4dd1a791077" />
<br><br>Рисунок 1 - Условие 1 части задания для 11 варианта
<br>
<img width="595" height="77" alt="image" src="https://github.com/user-attachments/assets/a00a7ecf-2766-4456-91b4-7916ffa25edf" />
<br><br>Рисунок 2 - Условие 2 части задания для 11 варианта
<br>
<img width="569" height="344" alt="image" src="https://github.com/user-attachments/assets/5338f00e-06a1-4749-9eab-f5dc534ae737" />
<br><br>Рисунок 3 - Условие 3 части задания для 11 варианта

Код:
```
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
// ОБЫЧНОЕ BST ДЛЯ СРАВНЕНИЯ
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
```
<br>
<img width="1073" height="504" alt="image" src="https://github.com/user-attachments/assets/9be37241-2122-41f1-86df-abd98f4932f7" />
<br><br>Рисунок 4 - Результат выполнения кода

**Контрольные вопросы:**
1. Что такое AVL-дерево? В чем его отличие от обычного BST?
AVL-дерево — это самобалансирующееся бинарное дерево поиска (BST), в котором для каждого узла разница высот его левого и правого поддеревьев не превышает 1 по модулю. Главное отличие от обычного BST в том, что обычный BST не следит за формой дерева: при вставке отсортированных ключей (1, 2, 3, 4, 5) оно вырождается в связный список высотой O(n). AVL-дерево при каждой вставке и удалении делает повороты, удерживая высоту дерева на уровне O(log n) даже в худшем случае. Пример: если вставлять числа по возрастанию (1..1000), обычный BST даст 1000 шагов на поиск последнего элемента, а AVL-дерево сделает около 10-14 шагов.

2. Что такое фактор баланса? Как он вычисляется?
Фактор баланса (balance factor) — это числовая мера перекоса конкретного узла. Он вычисляется как разность высот левого и правого поддеревьев: BF = высота(левое поддерево) - высота(правое поддерево). Допустимые значения в корректном AVL-дереве: -1, 0 и 1. Если получается 2 или -2, баланс нарушен и нужен поворот. Пример: у узла левое поддерево имеет высоту 3, правое — 1. Фактор баланса равен 3 - 1 = 2 — левая сторона выше нормы.

3. Какие существуют типы поворотов в AVL-дереве?
Различают малые (одинарные) и большие (двойные) повороты. Малые повороты: правый поворот (Left-Left / LL) и левый поворот (Right-Right / RR). Большие повороты: левый-правый поворот (Left-Right / LR) и правый-левый поворот (Right-Left / RL).

4. Когда применяется правый поворот? Левый поворот?
Правый поворот применяется, когда левое поддерево перевешивает (BF > 1) и у левого потомка перекос идет в ту же сторону или ровный (BF левого потомка >= 0). Узел опускается вправо, а его левый потомок поднимается на его место. Левый поворот применяется, когда правое поддерево перевешивает (BF < -1) и у правого потомка BF правого потомка <= 0. Узел опускается влево, а его правый потомок поднимается вверх. Пример: вставка 10, 20, 30 по порядку создает перекос вправо в корне 10 (BF = -2, у 20 BF = -1). Выполняется малый левый поворот вокруг 10, и корнем становится 20 с детьми 10 и 30.

5. Когда применяется левый-правый поворот? Правый-левый?
Большие повороты нужны, когда в ветке есть излом — у родителя и ребенка знаки фактора баланса противоположные. Левый-правый поворот применяется при BF > 1 и BF левого потомка < 0: сначала делается левый поворот на левом потомке, затем правый поворот на самом узле. Правый-левый поворот применяется при BF < -1 и BF правого потомка > 0: сначала делается правый поворот на правом потомке, затем левый поворот на самом узле. Пример: при вставке 10, 30, 20 у узла 10 перекос вправо (BF = -2), но у его правого ребенка 30 левый потомок 20 (BF = +1). Сначала поворачиваем 30 вправо, а затем 10 влево — в итоге корень 20, дети 10 и 30.

6. Какова сложность операций в AVL-дереве?
Для дерева из n узлов поиск, вставка и удаление занимают O(log n) в среднем и в худшем случае, так как высота дерева не превышает примерно 1.44 * log2(n + 2). Память требует O(n) на хранение узлов и указателей плюс O(log n) стек вызовов при рекурсии.

7. Почему AVL-дерево называется самобалансирующимся?
Потому что оно автоматически поддерживает свой баланс без внешнего вмешательства: после каждой модификации (вставки или удаления) дерево по пути обратно к корню проверяет высоты и факторы баланса и при необходимости само перестраивает связи поворотами.

8. Как часто происходит балансировка при вставке?
При каждой вставке алгоритм проходит вверх по ветке от нового листа до корня (не более O(log n) шагов) и проверяет баланс узлов, но сами повороты выполняются не на каждом шаге: при одной вставке достаточно не более одного одинарного или двойного поворота. После него высоты поддеревьев восстанавливаются, и выше по дереву баланс уже не нарушается. При удалении же поворотов по пути к корню может потребоваться несколько — до O(log n).

9. Чем AVL-дерево отличается от красно-черного дерева?
Оба дерева гарантируют O(log n) в худшем случае, но по-разному тратят ресурсы. AVL-дерево сбалансировано строже (разница высот не больше 1), поэтому его высота меньше, а поиск работает чуть быстрее, но при вставке и удалении повороты могут случаться чаще. Красно-черное дерево допускает больший перекос, зато при вставке требует не более 2 поворотов, поэтому вставка и удаление в среднем быстрее. Пример: если часто читают словарь и редко меняют, AVL-дерево чуть выигрывает в чтении; если поток частых вставок и удалений — красно-черное дерево экономит на перестройках.

10. Префиксное дерево (Trie)
Trie — это древовидная структура данных для хранения строк, где путь от корня до узла задает префикс или целое слово, а ребра соответствуют символам алфавита. Задачи, где оно применяется: автодополнение, поиск слов по префиксу, проверка орфографии и словари, IP-маршрутизация (поиск самого длинного совпадающего префикса).

12. Что такое Trie (префиксное дерево)? Для решения каких задач оно используется?
Trie — это древовидная структура данных для хранения строк, где путь от корня до узла задает префикс или целое слово, а ребра соответствуют символам алфавита. Задачи, где оно применяется: автодополнение, поиск слов по префиксу, проверка орфографии и словари, IP-маршрутизация (поиск самого длинного совпадающего префикса).

13. Какова сложность поиска в Trie? От чего она зависит?
Сложность поиска слова и проверки префикса равна O(L), где L — длина искомой строки, а не количество слов n в словаре. Она зависит от длины строки L и стоимости перехода по символу (в массиве указателей переход занимает O(1) времени). Пример: поиск слова из 6 букв займет примерно 6 шагов и при 100 словах, и при 100 000 слов.

14. Какая структура данных эффективнее для строк: Trie или хештаблица?
Зависит от задачи. Хештаблица обычно быстрее и экономнее по памяти при проверке наличия точного слова целиком, так как нет накладных расходов на узлы на каждый символ, а вычисление хеша строки занимает O(L). Trie эффективнее, когда нужны операции над префиксами (найти все слова на заданный префикс, автодополнение) или обход всех слов в алфавитном порядке.

15. Как реализовать автодополнение с помощью Trie?
Сначала проходим от корня по символам переданного префикса. Если какой-то символ отсутствует — возвращаем пустой список. Если дошли до конца префикса — запускаем обход (обычно DFS) из этого узла вниз по всем дочерним веткам, накапливая текущую строку, и собираем все слова, где отмечен конец слова. Пример: для префикса ca спускаемся в узел a и собираем из его поддерева car, cart, cat, catfish.

16. Каковы недостатки Trie? Какой объем памяти он требует?
Главный недостаток Trie — большой расход памяти: если в каждом узле хранить массив указателей на весь алфавит (например, 26 или 36 указателей), большинство ячеек в узлах будут пустыми, а на каждый символ создается отдельный узел. В худшем случае память оценивается как O(размер алфавита * число узлов) (в упрощенной оценке методички — O(алфавит * длина)). На коротких словах без общих префиксов хештаблица или сжатое дерево часто расходуют память заметно экономнее.
