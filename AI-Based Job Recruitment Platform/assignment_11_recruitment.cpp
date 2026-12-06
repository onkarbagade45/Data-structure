#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Candidate {
    int id;
    std::string name;
    int skillScore;
    int interviewScore;
    Candidate* left = nullptr;
    Candidate* right = nullptr;
};

struct Ranked {
    int total;
    std::string name;
    bool operator<(const Ranked& other) const { return total < other.total; }
};

Candidate* find(Candidate* node, int id) {
    while (node && node->id != id) node = id < node->id ? node->left : node->right;
    return node;
}
Candidate* insert(Candidate* node, Candidate* candidate) {
    if (!node) return candidate;
    if (candidate->id < node->id) node->left = insert(node->left, candidate);
    else node->right = insert(node->right, candidate);
    return node;
}
Candidate* minimum(Candidate* node) {
    while (node->left) node = node->left;
    return node;
}
Candidate* remove(Candidate* node, int id) {
    if (!node) return nullptr;
    if (id < node->id) node->left = remove(node->left, id);
    else if (id > node->id) node->right = remove(node->right, id);
    else {
        if (!node->left) { Candidate* right = node->right; delete node; return right; }
        if (!node->right) { Candidate* left = node->left; delete node; return left; }
        Candidate* successor = minimum(node->right);
        node->id = successor->id; node->name = successor->name;
        node->skillScore = successor->skillScore; node->interviewScore = successor->interviewScore;
        node->right = remove(node->right, successor->id);
    }
    return node;
}
void print(const Candidate* c) {
    std::cout << c->id << " | " << c->name << " | skill " << c->skillScore
              << " | interview " << c->interviewScore << '\n';
}
void inorder(const Candidate* n) { if (n) { inorder(n->left); print(n); inorder(n->right); } }
void preorder(const Candidate* n) { if (n) { print(n); preorder(n->left); preorder(n->right); } }
void postorder(const Candidate* n) { if (n) { postorder(n->left); postorder(n->right); print(n); } }
void destroy(Candidate* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }

int main() {
    Candidate* root = nullptr;
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n1 Add  2 Update  3 Remove  4 Search  5 Traversals"
                     "\n6 Merit ranking  7 Exit\nChoice: ";
        if (!(std::cin >> choice)) { destroy(root); return 0; }
        if (choice == 1 || choice == 2) {
            Candidate* candidate = nullptr;
            int id;
            std::cout << "Candidate ID: "; std::cin >> id;
            candidate = find(root, id);
            if (choice == 1 && candidate) { std::cout << "Candidate ID already exists.\n"; continue; }
            if (choice == 2 && !candidate) { std::cout << "Candidate not found.\n"; continue; }
            if (choice == 1) {
                candidate = new Candidate{};
                candidate->id = id;
                root = insert(root, candidate);
            }
            std::cout << "Name: "; std::getline(std::cin >> std::ws, candidate->name);
            std::cout << "Skill score: "; std::cin >> candidate->skillScore;
            std::cout << "Interview score: "; std::cin >> candidate->interviewScore;
        } else if (choice == 3) {
            int id; std::cout << "Candidate ID: "; std::cin >> id;
            if (!find(root, id)) std::cout << "Candidate not found.\n";
            else root = remove(root, id);
        } else if (choice == 4) {
            int id; std::cout << "Candidate ID: "; std::cin >> id;
            Candidate* c = find(root, id);
            if (c) print(c); else std::cout << "Candidate not found.\n";
        } else if (choice == 5) {
            std::cout << "Preorder:\n"; preorder(root);
            std::cout << "Inorder:\n"; inorder(root);
            std::cout << "Postorder:\n"; postorder(root);
            std::cout << "Level order:\n";
            std::queue<const Candidate*> pending;
            if (root) pending.push(root);
            while (!pending.empty()) {
                auto c = pending.front(); pending.pop(); print(c);
                if (c->left) pending.push(c->left);
                if (c->right) pending.push(c->right);
            }
        } else if (choice == 6) {
            std::priority_queue<Ranked> ranking;
            std::vector<const Candidate*> pending;
            if (root) pending.push_back(root);
            while (!pending.empty()) {
                const Candidate* c = pending.back(); pending.pop_back();
                ranking.push({c->skillScore + c->interviewScore, c->name});
                if (c->left) pending.push_back(c->left);
                if (c->right) pending.push_back(c->right);
            }
            while (!ranking.empty()) {
                std::cout << ranking.top().name << " | total " << ranking.top().total << '\n';
                ranking.pop();
            }
        } else if (choice != 7) std::cout << "Invalid choice.\n";
    }
    destroy(root);
}
