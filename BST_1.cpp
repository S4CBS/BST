#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    Node(int d) : data(d), left(nullptr), right(nullptr) {}
};

class BST {
public:
    Node* root;
    BST() { root = nullptr; }

    // ─────────────────────────────────────────────
    // addNode() — рекурсивное добавление узла
    // Возвращает указатель на (возможно новый) узел,
    // чтобы родитель мог обновить свою ссылку.
    // ─────────────────────────────────────────────
    Node* addNode(Node* node, int data) {
        if (node == nullptr)           // нашли пустое место — ставим новый узел
            return new Node(data);

        if (data < node->data)
            node->left = addNode(node->left, data);   // идём влево
        else if (data > node->data)
            node->right = addNode(node->right, data);   // идём вправо
        // если data == node->data — дубликат, ничего не делаем

        return node;   // возвращаем текущий узел обратно родителю
    }

    void insert(int data) {
        root = addNode(root, data);
    }

    // ─────────────────────────────────────────────
    // printTree() — рекурсивный обход и печать
    // Правое поддерево → текущий узел → левое поддерево
    // (дерево повёрнуто на 90°, правая ветка сверху)
    // ─────────────────────────────────────────────
    void printTree(Node* node, int space = 0, int indent = 4) {
        if (node == nullptr) return;

        space += indent;
        printTree(node->right, space);                  // сначала правое (оно будет сверху)

        cout << endl;
        for (int i = indent; i < space; i++) cout << " ";
        cout << node->data << "\n";

        printTree(node->left, space);                   // затем левое
    }

    void print() {
        cout << "Двоичное дерево поиска (повёрнутое на 90°):\n";
        printTree(root);
        cout << endl;
    }

    // ─────────────────────────────────────────────
    // depthTree() — рекурсивное вычисление высоты
    // Высота = 1 + максимум(высота левого, высота правого)
    // Пустое дерево имеет высоту 0.
    // ─────────────────────────────────────────────
    int depthTree(Node* node) {
        if (node == nullptr) return 0;

        int leftDepth = depthTree(node->left);
        int rightDepth = depthTree(node->right);

        return 1 + max(leftDepth, rightDepth);
    }

    int depth() {
        return depthTree(root);
    }

    // ─────────────────────────────────────────────
    // searchNode() — рекурсивный поиск узла
    // Возвращает указатель на найденный узел или nullptr.
    // Используем свойство BST: меньше → влево, больше → вправо.
    // ─────────────────────────────────────────────
    Node* searchNode(Node* node, int data) {
        if (node == nullptr)       return nullptr;   // узел не найден
        if (node->data == data)    return node;      // нашли

        if (data < node->data)
            return searchNode(node->left, data);    // ищем в левом поддереве
        else
            return searchNode(node->right, data);    // ищем в правом поддереве
    }

    Node* search(int data) {
        return searchNode(root, data);
    }

    // ─────────────────────────────────────────────
    // delTree() — рекурсивное удаление всего дерева
    // Сначала удаляем детей (постфиксный обход),
    // потом сам узел — иначе потеряем ссылки на детей.
    // ─────────────────────────────────────────────
    void delTree(Node* node) {
        if (node == nullptr) return;

        delTree(node->left);    // удаляем левое поддерево
        delTree(node->right);   // удаляем правое поддерево
        delete node;            // удаляем сам узел
    }

    void clear() {
        delTree(root);
        root = nullptr;         // сбрасываем корень — дерево пустое
    }

    // ─────────────────────────────────────────────
    // Вспомогательная для deleteNode: поиск преемника
    // ─────────────────────────────────────────────
    Node* getSuccessor(Node* node) {
        Node* successorParent = node;
        Node* successor = node;
        Node* current = node->right;

        while (current != nullptr) {
            successorParent = successor;
            successor = current;
            current = current->left;
        }

        if (successor != node->right) {
            successorParent->left = successor->right;
            successor->right = node->right;
        }

        return successor;
    }

    // ─────────────────────────────────────────────
    // delNode() — удаление определённого узла
    // Рекурсивная версия: возвращает новый корень поддерева.
    // ─────────────────────────────────────────────
    Node* delNode(Node* node, int data) {
        if (node == nullptr) return nullptr;   // узел не найден

        if (data < node->data) {
            node->left = delNode(node->left, data);   // ищем в левом
            return node;
        }
        else if (data > node->data) {
            node->right = delNode(node->right, data);   // ищем в правом
            return node;
        }

        // Нашли нужный узел — определяем случай:

        // лист
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }

        // только правый ребёнок
        if (node->left == nullptr) {
            Node* tmp = node->right;
            delete node;
            return tmp;
        }

        // только левый ребёнок
        if (node->right == nullptr) {
            Node* tmp = node->left;
            delete node;
            return tmp;
        }

        // два ребёнка — находим inorder successor (мин. в правом)
        Node* successor = node->right;
        while (successor->left != nullptr)
            successor = successor->left;

        node->data = successor->data;
        node->right = delNode(node->right, successor->data);  // удаляем преемника рекурсивно
        return node;
    }

    void deleteNode(int data) {
        root = delNode(root, data);
    }
};


int main() {
    setlocale(LC_ALL, "Rus");
    BST tree;

    // Вставка через рекурсивный addNode
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.print();

    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(65);
    tree.print();

    // depthTree — высота дерева
    cout << "Высота дерева: " << tree.depth() << "\n\n";

    // searchNode — поиск
    int val = 40;
    Node* found = tree.search(val);
    cout << "Поиск " << val << ": " << (found ? "найден" : "не найден") << "\n\n";

    // deleteNode — рекурсивное удаление узла
    tree.deleteNode(50);
    cout << "После удаления 50:\n";
    tree.print();

    cout << "Высота после удаления: " << tree.depth() << "\n\n";

    // delTree — удаление всего дерева
    tree.clear();
    cout << "После clear() — высота: " << tree.depth() << "\n";
    cout << "Дерево пустое: " << (tree.root == nullptr ? "да" : "нет") << "\n";

    return 0;
}