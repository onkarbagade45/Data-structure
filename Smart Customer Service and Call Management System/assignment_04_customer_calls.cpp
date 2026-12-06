#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <vector>

struct Call {
    int id;
    std::string customer;
    std::string request;
    int priority;
    int arrival;
};

struct HigherPriority {
    bool operator()(const Call& a, const Call& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrival > b.arrival;
    }
};

void ivr() {
    std::cout << "\nIVR support: 1 Billing, 2 Technical support, 3 Account help, 0 Return\nChoice: ";
    int option;
    if (!(std::cin >> option)) return;
    if (option == 0) return;
    if (option < 1 || option > 3) std::cout << "Invalid option.\n";
    else std::cout << "Your selection has been recorded.\n";
    ivr();
}

int main() {
    std::queue<Call> regular;
    std::priority_queue<Call, std::vector<Call>, HigherPriority> urgent;
    std::stack<Call> resolved;
    int nextId = 1, arrival = 0, choice = 0;
    while (choice != 6) {
        std::cout << "\n1 Receive call  2 Serve next  3 Waiting calls"
                     "\n4 Recently resolved  5 IVR  6 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1) {
            Call call{};
            call.id = nextId++;
            call.arrival = arrival++;
            std::cout << "Customer name: "; std::getline(std::cin >> std::ws, call.customer);
            std::cout << "Request: "; std::getline(std::cin, call.request);
            std::cout << "Urgent? (1 yes, 0 no): "; std::cin >> call.priority;
            if (call.priority) urgent.push(call); else regular.push(call);
            std::cout << "Call #" << call.id << " queued.\n";
        } else if (choice == 2) {
            Call call{};
            if (!urgent.empty()) { call = urgent.top(); urgent.pop(); }
            else if (!regular.empty()) { call = regular.front(); regular.pop(); }
            else { std::cout << "No calls waiting.\n"; continue; }
            std::cout << "Resolved call #" << call.id << " for " << call.customer << ".\n";
            resolved.push(call);
        } else if (choice == 3) {
            auto regularCopy = regular;
            auto urgentCopy = urgent;
            std::cout << "Urgent calls:\n";
            while (!urgentCopy.empty()) {
                const auto& c = urgentCopy.top();
                std::cout << '#' << c.id << ' ' << c.customer << " - " << c.request << '\n';
                urgentCopy.pop();
            }
            std::cout << "Regular calls:\n";
            while (!regularCopy.empty()) {
                const auto& c = regularCopy.front();
                std::cout << '#' << c.id << ' ' << c.customer << " - " << c.request << '\n';
                regularCopy.pop();
            }
        } else if (choice == 4) {
            auto history = resolved;
            while (!history.empty()) {
                std::cout << '#' << history.top().id << ' ' << history.top().customer
                          << " - " << history.top().request << '\n';
                history.pop();
            }
        } else if (choice == 5) ivr();
        else if (choice != 6) std::cout << "Invalid choice.\n";
    }
}
