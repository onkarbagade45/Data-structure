#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <vector>

struct File {
    std::string name;
    std::string folder;
    File* left = nullptr;
    File* right = nullptr;
};

struct Directory {
    std::string name;
    std::vector<std::unique_ptr<Directory>> children;
};

struct Task {
    std::string file;
    int priority;
    bool operator<(const Task& other) const { return priority < other.priority; }
};

File* addFile(File* root, const std::string& name, const std::string& folder) {
    if (!root) return new File{name, folder};
    if (name < root->name) root->left = addFile(root->left, name, folder);
    else if (name > root->name) root->right = addFile(root->right, name, folder);
    else std::cout << "A file with that name already exists.\n";
    return root;
}

void preorder(const File* node) {
    if (!node) return;
    std::cout << node->name << " (" << node->folder << ")\n";
    preorder(node->left); preorder(node->right);
}
void inorder(const File* node) {
    if (!node) return;
    inorder(node->left);
    std::cout << node->name << " (" << node->folder << ")\n";
    inorder(node->right);
}
void postorder(const File* node) {
    if (!node) return;
    postorder(node->left); postorder(node->right);
    std::cout << node->name << " (" << node->folder << ")\n";
}
void destroy(File* node) {
    if (!node) return;
    destroy(node->left); destroy(node->right); delete node;
}

Directory* findDirectory(Directory* directory, const std::string& name) {
    if (directory->name == name) return directory;
    for (auto& child : directory->children)
        if (auto* found = findDirectory(child.get(), name)) return found;
    return nullptr;
}
void printDirectories(const Directory* directory, int depth = 0) {
    std::cout << std::string(static_cast<std::size_t>(depth) * 2, ' ') << directory->name << "/\n";
    for (const auto& child : directory->children) printDirectories(child.get(), depth + 1);
}

int main() {
    Directory root{"root", {}};
    File* files = nullptr;
    std::priority_queue<Task> tasks;
    int choice = 0;
    while (choice != 8) {
        std::cout << "\n1 Create folder  2 Add file  3 Directory preorder"
                     "\n4 File BST traversals  5 Search file  6 Add priority task"
                     "\n7 Process next task  8 Exit\nChoice: ";
        if (!(std::cin >> choice)) { destroy(files); return 0; }
        if (choice == 1) {
            std::string parent, name;
            std::cout << "Parent folder name (root for top-level): "; std::getline(std::cin >> std::ws, parent);
            std::cout << "New folder name: "; std::getline(std::cin, name);
            Directory* directory = findDirectory(&root, parent);
            if (!directory) std::cout << "Parent folder not found.\n";
            else directory->children.push_back(std::make_unique<Directory>(Directory{name, {}}));
        } else if (choice == 2) {
            std::string folder, name;
            std::cout << "Folder name: "; std::getline(std::cin >> std::ws, folder);
            if (!findDirectory(&root, folder)) { std::cout << "Folder not found.\n"; continue; }
            std::cout << "File name: "; std::getline(std::cin, name);
            files = addFile(files, name, folder);
        } else if (choice == 3) printDirectories(&root);
        else if (choice == 4) {
            std::cout << "Preorder:\n"; preorder(files);
            std::cout << "Inorder:\n"; inorder(files);
            std::cout << "Postorder:\n"; postorder(files);
            std::cout << "Level order:\n";
            std::queue<const File*> pending;
            if (files) pending.push(files);
            while (!pending.empty()) {
                const File* file = pending.front(); pending.pop();
                std::cout << file->name << " (" << file->folder << ")\n";
                if (file->left) pending.push(file->left);
                if (file->right) pending.push(file->right);
            }
        } else if (choice == 5) {
            std::string name; std::cout << "File name: "; std::getline(std::cin >> std::ws, name);
            const File* node = files;
            while (node && node->name != name) node = name < node->name ? node->left : node->right;
            if (node) std::cout << "Found in " << node->folder << "/\n"; else std::cout << "File not found.\n";
        } else if (choice == 6) {
            Task task;
            std::cout << "File name: "; std::getline(std::cin >> std::ws, task.file);
            std::cout << "Priority (higher number first): "; std::cin >> task.priority;
            tasks.push(task);
            std::cout << "Priority task added.\n";
            if (!tasks.empty()) std::cout << "Next task: " << tasks.top().file << '\n';
        } else if (choice == 7) {
            if (tasks.empty()) std::cout << "No priority tasks waiting.\n";
            else {
                const Task task = tasks.top();
                tasks.pop();
                std::cout << "Processed priority task: " << task.file << '\n';
            }
        } else if (choice != 8) std::cout << "Invalid choice.\n";
    }
    destroy(files);
}
