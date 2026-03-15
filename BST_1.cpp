#include <iostream>

using namespace std;

// Node class for Binary Search Tree
class Node {
public:
    int data;
    Node* left;
    Node* right;
};

// Binary Search Tree class 
class BST {
public:
    Node* root;

    BST() { root = nullptr; }

    Node* getSuccessor(Node* node) {
        Node* successorParent = node; // Родитель приемника
        Node* successor = node; // кандидат в приемники
        Node* current = node->right; // разведчик

        while (current != nullptr) {
            successorParent = successor;
            successor = current;
            current = current->left;
        }

        if (successor != node->right) {
            successorParent->left = successor->right; // теперь смотрит на самый новый наименьший в правом
            successor->right = node->right;
        }

        return successor;
    }

    void insert(int data) {
        Node* node = new Node(data);

        if (root == nullptr) {
            root = node;  // дерево пустое — новый узел становится корнем
            return;
        }

        Node* currentNode = root;
        Node* parentNode = nullptr;

        while (true) {
            parentNode = currentNode; // Перемещаем parrent к current пока не найдем пустующее местечеко

            if (data < currentNode->data) {
                currentNode = currentNode->left;
                if (currentNode == nullptr) {
                    parentNode->left = node;
                    break;
                }
            }
            else if (data > currentNode->data) {
                currentNode = currentNode->right;
                if (currentNode == nullptr) {
                    parentNode->right = node;
                    break;
                }
            }
        }

    }

    void deleteNode(int data) {
        if (root == nullptr) return;

        Node* currentNode = root;
        Node* parentNode = nullptr;

        // Ищем узел
        while (currentNode->data != data) {
            parentNode = currentNode;

            if (data < currentNode->data)
                currentNode = currentNode->left;
            else
                currentNode = currentNode->right;

            if (currentNode == nullptr) return;
        }

        // 2. Узел без детей (лист)
        if (currentNode->left == nullptr && currentNode->right == nullptr) {
            if (parentNode == nullptr)
                root = nullptr;
            else if (parentNode->left == currentNode)
                parentNode->left = nullptr;
            else
                parentNode->right = nullptr;
        }

        // Узел только с левым ребёнком
        else if (currentNode->right == nullptr) {
            if (parentNode == nullptr)
                root = currentNode->left;
            else if (parentNode->left == currentNode)
                parentNode->left = currentNode->left;
            else
                parentNode->right = currentNode->left;
        }

        // Узел только с правым ребёнком
        else if (currentNode->left == nullptr) {
            if (parentNode == nullptr)
                root = currentNode->right;
            else if (parentNode->left == currentNode)
                parentNode->left = currentNode->right;
            else
                parentNode->right = currentNode->right;
        }

        // Узел с двумя детьми
        else {
            Node* successor = getSuccessor(currentNode);

            if (parentNode == nullptr)
                root = successor;
            else if (parentNode->left == currentNode)
                parentNode->left = successor;
            else
                parentNode->right = successor;

            successor->left = currentNode->left;
        }

        delete currentNode;
    }

    // Рекурсивная функция для печати дерева
    void printTree(Node* node, int space = 0, int indent = 4) {
        if (node == nullptr) return;

        space += indent;
        // Сначала печатаем правое поддерево (чтобы оно было сверху)
        printTree(node->right, space);

        std::cout << std::endl;
        for (int i = indent; i < space; i++) std::cout << " ";
        std::cout << node->data << "\n";

        // Затем левое поддерево
        printTree(node->left, space);
    }

    // Метод вывода дерева
    void print() {
        std::cout << "Двоичное дерево поиска (повёрнутое на 90°):\n";
        printTree(root);
        std::cout << std::endl;
    }
};



int main()
{
    setlocale(LC_ALL, "Rus");
    BST tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);

    // Выводим дерево
    tree.print();

    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(65);

    // Выводим дерево
    tree.print();

    tree.deleteNode(50);

    // Выводим дерево
    tree.print();

    return 0;
}