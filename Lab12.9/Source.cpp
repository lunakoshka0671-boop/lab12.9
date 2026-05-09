#include <iostream>
#include <vector>

using namespace std;

// Структура вузла дерева
struct Node {
    int info;
    Node* left;
    Node* right;
};

// --- Прототипи функцій (щоб уникнути помилок ідентифікаторів) ---
Node* CreateNode(int value);
Node* InsertBST(Node* root, int value);
void PrintTree(Node* root, int level);
void DeleteSubtree(Node*& root);
Node* DetachSubtree(Node* root, int value);
void StoreInorder(Node* root, vector<int>& arr);
Node* BuildBalancedTree(vector<int>& arr, int left, int right);
Node* BalanceBST(Node* root);
int CountK(Node* root, int k);
void InfixOrder(Node* root);
Node* DeleteNode(Node* root, int value);
Node* FindMin(Node* root);

// --- Реалізація функцій ---

Node* CreateNode(int value) {
    Node* newNode = new Node;
    newNode->info = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* InsertBST(Node* root, int value) {
    if (root == NULL) return CreateNode(value);
    if (value < root->info)
        root->left = InsertBST(root->left, value);
    else
        root->right = InsertBST(root->right, value);
    return root;
}

void PrintTree(Node* root, int level) {
    if (root == NULL) return;
    PrintTree(root->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << "--[" << root->info << "]" << endl;
    PrintTree(root->left, level + 1);
}

void DeleteSubtree(Node*& root) {
    if (root != NULL) {
        DeleteSubtree(root->left);
        DeleteSubtree(root->right);
        delete root;
        root = NULL;
    }
}

Node* DetachSubtree(Node* root, int value) {
    if (root == NULL) return NULL;
    if (root->info == value) {
        DeleteSubtree(root);
        return NULL;
    }
    if (value < root->info)
        root->left = DetachSubtree(root->left, value);
    else
        root->right = DetachSubtree(root->right, value);
    return root;
}

void StoreInorder(Node* root, vector<int>& arr) {
    if (root != NULL) {
        StoreInorder(root->left, arr);
        arr.push_back(root->info);
        StoreInorder(root->right, arr);
    }
}

Node* BuildBalancedTree(vector<int>& arr, int left, int right) {
    if (left > right) return NULL;
    int mid = (left + right) / 2;
    Node* root = CreateNode(arr[mid]);
    root->left = BuildBalancedTree(arr, left, mid - 1);
    root->right = BuildBalancedTree(arr, mid + 1, right);
    return root;
}

Node* BalanceBST(Node* root) {
    if (root == NULL) return NULL;
    vector<int> arr;
    StoreInorder(root, arr);
    DeleteSubtree(root);
    return BuildBalancedTree(arr, 0, arr.size() - 1);
}

int CountK(Node* root, int k) {
    if (root == NULL) return 0;
    int count = (root->info == k) ? 1 : 0;
    return count + CountK(root->left, k) + CountK(root->right, k);
}

void InfixOrder(Node* root) {
    if (root != NULL) {
        InfixOrder(root->left);
        cout << root->info << " ";
        InfixOrder(root->right);
    }
}

Node* FindMin(Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

Node* DeleteNode(Node* root, int value) {
    if (root == NULL) return NULL;
    if (value < root->info) root->left = DeleteNode(root->left, value);
    else if (value > root->info) root->right = DeleteNode(root->right, value);
    else {
        if (root->left == NULL && root->right == NULL) {
            delete root; return NULL;
        }
        if (root->left == NULL) {
            Node* temp = root->right; delete root; return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left; delete root; return temp;
        }
        Node* temp = FindMin(root->right);
        root->info = temp->info;
        root->right = DeleteNode(root->right, temp->info);
    }
    return root;
}

void Menu() {
    cout << "\n========== MENU ==========\n";
    cout << "1. Створити BST (кілька елементів)\n";
    cout << "2. Вивести дерево\n";
    cout << "3. Додати елемент\n";
    cout << "4. Видалити елемент (вузол)\n";
    cout << "5. Балансувати дерево\n";
    cout << "6. Кількість входжень k (Вар. 24)\n";
    cout << "7. Інфіксний обхід\n";
    cout << "8. Видалити гілку за значенням\n";
    cout << "9. Видалити все дерево\n";
    cout << "0. Вихід\n";
    cout << "==========================\n";
}

int main() {
    setlocale(LC_ALL, "ukr");
    Node* root = NULL;
    int choice, value, count, k;

    do {
        Menu();
        cout << "Ваш вибір: "; cin >> choice;
        switch (choice) {
        case 1:
            cout << "Кількість: "; cin >> count;
            for (int i = 0; i < count; i++) {
                cout << "Значення: "; cin >> value;
                root = InsertBST(root, value);
            }
            break;
        case 2:
            cout << "\nСтруктура дерева:\n";
            PrintTree(root, 0);
            break;
        case 3:
            cout << "Значення: "; cin >> value;
            root = InsertBST(root, value);
            break;
        case 4:
            cout << "Значення для видалення: "; cin >> value;
            root = DeleteNode(root, value);
            break;
        case 5:
            root = BalanceBST(root);
            cout << "Дерево збалансовано.\n";
            break;
        case 6:
            cout << "Введіть k: "; cin >> k;
            cout << "Результат: " << CountK(root, k) << endl;
            break;
        case 7:
            InfixOrder(root); cout << endl;
            break;
        case 8:
            cout << "Корінь гілки: "; cin >> value;
            root = DetachSubtree(root, value);
            break;
        case 9:
            DeleteSubtree(root);
            cout << "Дерево очищено.\n";
            break;
        }
    } while (choice != 0);
    return 0;
}