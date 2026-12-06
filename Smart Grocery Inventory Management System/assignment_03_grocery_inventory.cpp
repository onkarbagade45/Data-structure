#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Product {
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;
    std::string expiry;
};

void display(const Product& p) {
    std::cout << p.id << " | " << p.name << " | " << p.category << " | "
              << p.price << " | " << p.quantity << " | " << p.expiry << '\n';
}

int main() {
    std::vector<Product> products;
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n1 Add  2 Update  3 Delete  4 Display  5 Search by ID/name"
                     "\n6 Sort  7 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1 || choice == 2) {
            Product p{};
            if (choice == 2) {
                std::cout << "Product ID to update: "; std::cin >> p.id;
                auto it = std::find_if(products.begin(), products.end(), [&](const Product& x) { return x.id == p.id; });
                if (it == products.end()) { std::cout << "Product not found.\n"; continue; }
                std::cout << "Name: "; std::getline(std::cin >> std::ws, p.name);
                std::cout << "Category: "; std::getline(std::cin, p.category);
                std::cout << "Price: "; std::cin >> p.price;
                std::cout << "Quantity: "; std::cin >> p.quantity;
                std::cout << "Expiry date (YYYY-MM-DD): "; std::cin >> p.expiry;
                *it = p;
            } else {
                std::cout << "Product ID: "; std::cin >> p.id;
                if (std::any_of(products.begin(), products.end(), [&](const Product& x) { return x.id == p.id; })) {
                    std::cout << "Product ID already exists.\n"; continue;
                }
                std::cout << "Name: "; std::getline(std::cin >> std::ws, p.name);
                std::cout << "Category: "; std::getline(std::cin, p.category);
                std::cout << "Price: "; std::cin >> p.price;
                std::cout << "Quantity: "; std::cin >> p.quantity;
                std::cout << "Expiry date (YYYY-MM-DD): "; std::cin >> p.expiry;
                products.push_back(p);
            }
        } else if (choice == 3) {
            int id; std::cout << "Product ID: "; std::cin >> id;
            auto it = std::find_if(products.begin(), products.end(), [=](const Product& p) { return p.id == id; });
            if (it == products.end()) std::cout << "Product not found.\n"; else products.erase(it);
        } else if (choice == 4) {
            for (const auto& p : products) display(p);
        } else if (choice == 5) {
            int mode; std::cout << "Search by 1 ID or 2 name: "; std::cin >> mode;
            bool found = false;
            if (mode == 1) {
                int id; std::cout << "Product ID: "; std::cin >> id;
                for (const auto& p : products) if (p.id == id) { display(p); found = true; }
            } else if (mode == 2) {
                std::string name; std::cout << "Name: "; std::getline(std::cin >> std::ws, name);
                for (const auto& p : products) if (p.name.find(name) != std::string::npos) { display(p); found = true; }
            }
            if (!found) std::cout << "No matching product.\n";
        } else if (choice == 6) {
            int key; std::cout << "Sort by 1 price, 2 quantity, 3 expiry: "; std::cin >> key;
            auto sorted = products;
            if (key == 1) std::sort(sorted.begin(), sorted.end(), [](const Product& a, const Product& b) { return a.price < b.price; });
            else if (key == 2) std::sort(sorted.begin(), sorted.end(), [](const Product& a, const Product& b) { return a.quantity < b.quantity; });
            else if (key == 3) std::sort(sorted.begin(), sorted.end(), [](const Product& a, const Product& b) { return a.expiry < b.expiry; });
            else { std::cout << "Invalid sort key.\n"; continue; }
            for (const auto& p : sorted) display(p);
        } else if (choice != 7) std::cout << "Invalid choice.\n";
    }
}
