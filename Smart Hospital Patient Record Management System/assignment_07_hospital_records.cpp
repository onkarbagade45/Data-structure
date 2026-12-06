#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

template <typename Record>
class LinkedHashRegistry {
    struct Node {
        Record record;
        Node* next;
        Node* bucketNext;
    };

public:
    explicit LinkedHashRegistry(std::size_t bucketCount = 17)
        : buckets_(bucketCount, nullptr) {}

    LinkedHashRegistry(const LinkedHashRegistry&) = delete;
    LinkedHashRegistry& operator=(const LinkedHashRegistry&) = delete;

    ~LinkedHashRegistry() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
    }

    bool insert(const Record& record) {
        const auto index = bucket(record.id);
        for (Node* node = buckets_[index]; node; node = node->bucketNext)
            if (node->record.id == record.id) return false;
        Node* node = new Node{record, head_, buckets_[index]};
        head_ = node;
        buckets_[index] = node;
        return true;
    }

    Record* find(int id) {
        for (Node* node = buckets_[bucket(id)]; node; node = node->bucketNext)
            if (node->record.id == id) return &node->record;
        return nullptr;
    }

    bool erase(int id) {
        Node** listLink = &head_;
        while (*listLink && (*listLink)->record.id != id) listLink = &(*listLink)->next;
        if (!*listLink) return false;
        Node* target = *listLink;
        *listLink = target->next;

        Node** bucketLink = &buckets_[bucket(id)];
        while (*bucketLink != target) bucketLink = &(*bucketLink)->bucketNext;
        *bucketLink = target->bucketNext;
        delete target;
        return true;
    }

    template <typename Function>
    void forEach(Function function) const {
        for (Node* node = head_; node; node = node->next) function(node->record);
    }

private:
    std::size_t bucket(int id) const {
        const auto positive = id < 0 ? -static_cast<long long>(id) : id;
        return static_cast<std::size_t>(positive) % buckets_.size();
    }

    std::vector<Node*> buckets_;
    Node* head_ = nullptr;
};

struct Patient {
    int id;
    std::string name;
    int age;
    std::string diagnosis;
};

int main() {
    LinkedHashRegistry<Patient> patients;
    int choice = 0;
    while (choice != 5) {
        std::cout << "\n1 Register patient  2 Update  3 Discharge  4 Display/search  5 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1 || choice == 2) {
            Patient patient{};
            if (choice == 2) {
                std::cout << "Patient ID: "; std::cin >> patient.id;
                Patient* existing = patients.find(patient.id);
                if (!existing) { std::cout << "Patient not found.\n"; continue; }
                std::cout << "Name: "; std::getline(std::cin >> std::ws, patient.name);
                std::cout << "Age: "; std::cin >> patient.age;
                std::cout << "Diagnosis: "; std::getline(std::cin >> std::ws, patient.diagnosis);
                *existing = patient;
            } else {
                std::cout << "Unique patient ID: "; std::cin >> patient.id;
                std::cout << "Name: "; std::getline(std::cin >> std::ws, patient.name);
                std::cout << "Age: "; std::cin >> patient.age;
                std::cout << "Diagnosis: "; std::getline(std::cin >> std::ws, patient.diagnosis);
                if (!patients.insert(patient)) std::cout << "Patient ID already exists.\n";
            }
        } else if (choice == 3) {
            int id; std::cout << "Patient ID to discharge: "; std::cin >> id;
            std::cout << (patients.erase(id) ? "Patient discharged.\n" : "Patient not found.\n");
        } else if (choice == 4) {
            int mode; std::cout << "1 Display all  2 Search by ID: "; std::cin >> mode;
            auto print = [](const Patient& p) {
                std::cout << p.id << " | " << p.name << " | age " << p.age << " | " << p.diagnosis << '\n';
            };
            if (mode == 1) patients.forEach(print);
            else if (mode == 2) {
                int id; std::cout << "Patient ID: "; std::cin >> id;
                Patient* patient = patients.find(id);
                if (patient) print(*patient); else std::cout << "Patient not found.\n";
            }
        } else if (choice != 5) std::cout << "Invalid choice.\n";
    }
}
