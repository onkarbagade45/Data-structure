#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string category;
    std::string department;
    bool available;
};

struct BookNode {
    Book book;
    BookNode* left = nullptr;
    BookNode* right = nullptr;
};

BookNode* insert(BookNode* root, const Book& book) {
    if (!root) return new BookNode{book};
    if (book.id < root->book.id) root->left = insert(root->left, book);
    else root->right = insert(root->right, book);
    return root;
}

void inorder(const BookNode* node) {
    if (!node) return;
    inorder(node->left);
    std::cout << node->book.id << " | " << node->book.title << '\n';
    inorder(node->right);
}

void preorder(const BookNode* node) {
    if (!node) return;
    std::cout << node->book.id << " | " << node->book.title << '\n';
    preorder(node->left);
    preorder(node->right);
}

void destroy(BookNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void show(const Book& book) {
    std::cout << book.id << " | " << book.title << " | " << book.category
              << " | " << book.department << " | "
              << (book.available ? "Available" : "Checked out") << '\n';
}

int main() {
    std::vector<Book> books;
    std::unordered_map<int, std::size_t> idIndex;
    std::multimap<std::string, int> titleIndex;
    int choice = 0;
    while (choice != 8) {
        std::cout << "\n1 Add  2 Delete  3 Search  4 Sort/display  5 Available report"
                     "\n6 Category/department report  7 Tree traversals  8 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1) {
            Book book{};
            std::cout << "Book ID: "; std::cin >> book.id;
            if (idIndex.count(book.id)) {
                std::cout << "Book ID already exists.\n"; continue;
            }
            std::cout << "Title: "; std::getline(std::cin >> std::ws, book.title);
            std::cout << "Category: "; std::getline(std::cin, book.category);
            std::cout << "Department: "; std::getline(std::cin, book.department);
            std::cout << "Available (1 yes, 0 no): "; std::cin >> book.available;
            books.push_back(book);
            idIndex[book.id] = books.size() - 1;
            titleIndex.emplace(book.title, book.id);
        } else if (choice == 2) {
            int id; std::cout << "Book ID: "; std::cin >> id;
            auto indexed = idIndex.find(id);
            if (indexed == idIndex.end()) {
                std::cout << "Book not found.\n";
            } else {
                const std::size_t position = indexed->second;
                const auto titleRange = titleIndex.equal_range(books[position].title);
                for (auto title = titleRange.first; title != titleRange.second; ++title) {
                    if (title->second == id) { titleIndex.erase(title); break; }
                }
                books.erase(books.begin() + static_cast<std::ptrdiff_t>(position));
                idIndex.erase(indexed);
                for (std::size_t i = position; i < books.size(); ++i) idIndex[books[i].id] = i;
            }
        } else if (choice == 3) {
            int mode; std::cout << "Search by 1 ID or 2 title: "; std::cin >> mode;
            if (mode == 1) {
                int id; std::cout << "Book ID: "; std::cin >> id;
                auto it = idIndex.find(id);
                if (it == idIndex.end()) std::cout << "Book not found.\n";
                else show(books[it->second]);
            } else {
                std::string title; std::cout << "Title: "; std::getline(std::cin >> std::ws, title);
                bool found = false;
                const auto matches = titleIndex.equal_range(title);
                for (auto it = matches.first; it != matches.second; ++it) {
                    show(books[idIndex.at(it->second)]);
                    found = true;
                }
                if (!found) {
                    for (const auto& book : books)
                        if (book.title.find(title) != std::string::npos) { show(book); found = true; }
                }
                if (!found) std::cout << "No matching titles.\n";
            }
        } else if (choice == 4 || choice == 5 || choice == 6) {
            std::vector<Book> result;
            result.reserve(books.size());
            for (const auto& book : books) result.push_back(book);
            if (choice == 5) result.erase(std::remove_if(result.begin(), result.end(), [](const Book& b) { return !b.available; }), result.end());
            if (choice == 6) {
                int mode; std::cout << "Group by 1 category or 2 department: "; std::cin >> mode;
                std::sort(result.begin(), result.end(), [=](const Book& a, const Book& b) {
                    return mode == 1 ? a.category < b.category : a.department < b.department;
                });
            } else if (choice == 4) {
                int mode; std::cout << "Sort by 1 ID or 2 title: "; std::cin >> mode;
                std::sort(result.begin(), result.end(), [=](const Book& a, const Book& b) {
                    return mode == 1 ? a.id < b.id : a.title < b.title;
                });
            }
            for (const auto& book : result) show(book);
        } else if (choice == 7) {
            BookNode* root = nullptr;
            for (const auto& book : books) root = insert(root, book);
            std::cout << "Preorder (ID BST):\n"; preorder(root);
            std::cout << "Inorder (ID BST):\n"; inorder(root);
            std::cout << "Level order (ID BST):\n";
            std::queue<const BookNode*> pending;
            if (root) pending.push(root);
            while (!pending.empty()) {
                auto node = pending.front(); pending.pop();
                std::cout << node->book.id << " | " << node->book.title << '\n';
                if (node->left) pending.push(node->left);
                if (node->right) pending.push(node->right);
            }
            destroy(root);
        } else if (choice != 8) std::cout << "Invalid choice.\n";
    }
}
