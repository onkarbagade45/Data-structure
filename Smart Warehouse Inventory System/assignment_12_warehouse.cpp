#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Product {
    int id;
    std::string name;
    int quantity;
    int reorderLevel;
    Product* left = nullptr;
    Product* right = nullptr;
};

struct RestockRequest {
    int shortage;
    int id;
    std::string name;
    bool operator<(const RestockRequest& other) const { return shortage < other.shortage; }
};

Product* find(Product* node, int id) {
    while (node && node->id != id) node = id < node->id ? node->left : node->right;
    return node;
}
Product* insert(Product* node, Product* product) {
    if (!node) return product;
    if (product->id < node->id) node->left = insert(node->left, product);
    else node->right = insert(node->right, product);
    return node;
}
Product* minimum(Product* node) { while (node->left) node = node->left; return node; }
Product* remove(Product* node, int id) {
    if (!node) return nullptr;
    if (id < node->id) node->left = remove(node->left, id);
    else if (id > node->id) node->right = remove(node->right, id);
    else {
        if (!node->left) { Product* right = node->right; delete node; return right; }
        if (!node->right) { Product* left = node->left; delete node; return left; }
        Product* next = minimum(node->right);
        node->id = next->id; node->name = next->name;
        node->quantity = next->quantity; node->reorderLevel = next->reorderLevel;
        node->right = remove(node->right, next->id);
    }
    return node;
}
void show(const Product* p) {
    std::cout << p->id << " | " << p->name << " | quantity " << p->quantity
              << " | reorder at " << p->reorderLevel << '\n';
}
void preorder(const Product* n) { if (n) { show(n); preorder(n->left); preorder(n->right); } }
void inorder(const Product* n) { if (n) { inorder(n->left); show(n); inorder(n->right); } }
void postorder(const Product* n) { if (n) { postorder(n->left); postorder(n->right); show(n); } }
void destroy(Product* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }

int main() {
    Product* root = nullptr;
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n1 Add  2 Update quantity  3 Remove  4 Search  5 Traversals"
                     "\n6 Restock priority queue  7 Exit\nChoice: ";
        if (!(std::cin >> choice)) { destroy(root); return 0; }
        if (choice == 1) {
            auto* p = new Product{};
            std::cout << "Product ID: "; std::cin >> p->id;
            if (find(root, p->id)) { delete p; std::cout << "Product ID already exists.\n"; continue; }
            std::cout << "Name: "; std::getline(std::cin >> std::ws, p->name);
            std::cout << "Quantity: "; std::cin >> p->quantity;
            std::cout << "Reorder level: "; std::cin >> p->reorderLevel;
            root = insert(root, p);
        } else if (choice == 2) {
            int id; std::cout << "Product ID: "; std::cin >> id;
            Product* p = find(root, id);
            if (!p) std::cout << "Product not found.\n";
            else { std::cout << "New quantity: "; std::cin >> p->quantity; }
        } else if (choice == 3) {
            int id; std::cout << "Product ID: "; std::cin >> id;
            if (!find(root, id)) std::cout << "Product not found.\n";
            else root = remove(root, id);
        } else if (choice == 4) {
            int id; std::cout << "Product ID: "; std::cin >> id;
            Product* p = find(root, id);
            if (p) show(p); else std::cout << "Product not found.\n";
        } else if (choice == 5) {
            std::cout << "Preorder:\n"; preorder(root);
            std::cout << "Inorder:\n"; inorder(root);
            std::cout << "Postorder:\n"; postorder(root);
            std::cout << "Level order:\n";
            std::queue<const Product*> pending;
            if (root) pending.push(root);
            while (!pending.empty()) {
                auto p = pending.front(); pending.pop(); show(p);
                if (p->left) pending.push(p->left);
                if (p->right) pending.push(p->right);
            }
        } else if (choice == 6) {
            std::priority_queue<RestockRequest> restock;
            std::vector<Product*> pending;
            if (root) pending.push_back(root);
            while (!pending.empty()) {
                Product* p = pending.back(); pending.pop_back();
                if (p->quantity < p->reorderLevel)
                    restock.push({p->reorderLevel - p->quantity, p->id, p->name});
                if (p->left) pending.push_back(p->left);
                if (p->right) pending.push_back(p->right);
            }
            if (restock.empty()) std::cout << "No urgent restocking required.\n";
            while (!restock.empty()) {
                const auto& r = restock.top();
                std::cout << r.id << " | " << r.name << " | shortage " << r.shortage << '\n';
                restock.pop();
            }
        } else if (choice != 7) std::cout << "Invalid choice.\n";
    }
    destroy(root);
}
