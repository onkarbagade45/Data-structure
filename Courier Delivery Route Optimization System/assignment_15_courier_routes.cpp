#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class WeightedGraph {
    struct Edge { int from; int to; double cost; };
    std::vector<std::string> names_;
    std::unordered_map<std::string, int> indexes_;
    std::vector<std::vector<std::pair<int, double>>> adjacency_;
    std::vector<Edge> edges_;

    static void mergeSortEdges(std::vector<Edge>& edges, std::vector<Edge>& buffer,
                               std::size_t begin, std::size_t end) {
        if (end - begin < 2) return;
        const std::size_t middle = begin + (end - begin) / 2;
        mergeSortEdges(edges, buffer, begin, middle);
        mergeSortEdges(edges, buffer, middle, end);
        std::size_t left = begin, right = middle, output = begin;
        while (left < middle && right < end) {
            if (edges[left].cost <= edges[right].cost) buffer[output++] = edges[left++];
            else buffer[output++] = edges[right++];
        }
        while (left < middle) buffer[output++] = edges[left++];
        while (right < end) buffer[output++] = edges[right++];
        std::copy(buffer.begin() + begin, buffer.begin() + end, edges.begin() + begin);
    }

    int ensureVertex(const std::string& name) {
        auto found = indexes_.find(name);
        if (found != indexes_.end()) return found->second;
        const int index = static_cast<int>(names_.size());
        indexes_[name] = index;
        names_.push_back(name);
        adjacency_.emplace_back();
        return index;
    }

public:
    void addLocation(const std::string& name) { ensureVertex(name); }

    void addConnection(const std::string& from, const std::string& to, double cost) {
        if (cost < 0) {
            std::cout << "Connection cost must be non-negative.\n";
            return;
        }
        const int a = ensureVertex(from);
        const int b = ensureVertex(to);
        adjacency_[a].push_back({b, cost});
        adjacency_[b].push_back({a, cost});
        edges_.push_back({a, b, cost});
    }

    void traverse(const std::string& start, bool depthFirst) const {
        auto startIt = indexes_.find(start);
        if (startIt == indexes_.end()) { std::cout << "Location not found.\n"; return; }
        std::vector<bool> visited(names_.size(), false);
        if (depthFirst) {
            std::vector<int> pending{startIt->second};
            std::cout << "DFS: ";
            while (!pending.empty()) {
                int current = pending.back(); pending.pop_back();
                if (visited[current]) continue;
                visited[current] = true;
                std::cout << names_[current] << ' ';
                for (auto it = adjacency_[current].rbegin(); it != adjacency_[current].rend(); ++it)
                    if (!visited[it->first]) pending.push_back(it->first);
            }
        } else {
            std::queue<int> pending;
            pending.push(startIt->second);
            visited[startIt->second] = true;
            std::cout << "BFS: ";
            while (!pending.empty()) {
                int current = pending.front(); pending.pop();
                std::cout << names_[current] << ' ';
                for (const auto& neighbor : adjacency_[current]) {
                    if (!visited[neighbor.first]) {
                        visited[neighbor.first] = true;
                        pending.push(neighbor.first);
                    }
                }
            }
        }
        std::cout << '\n';
    }

    void shortestPath(const std::string& from, const std::string& to) const {
        auto startIt = indexes_.find(from), endIt = indexes_.find(to);
        if (startIt == indexes_.end() || endIt == indexes_.end()) {
            std::cout << "Start or destination location not found.\n"; return;
        }
        const double infinity = std::numeric_limits<double>::infinity();
        std::vector<double> distance(names_.size(), infinity);
        std::vector<int> previous(names_.size(), -1);
        using Entry = std::pair<double, int>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
        distance[startIt->second] = 0;
        pending.push({0, startIt->second});
        while (!pending.empty()) {
            auto [cost, current] = pending.top(); pending.pop();
            if (cost != distance[current]) continue;
            if (current == endIt->second) break;
            for (const auto& [neighbor, edgeCost] : adjacency_[current]) {
                if (cost + edgeCost < distance[neighbor]) {
                    distance[neighbor] = cost + edgeCost;
                    previous[neighbor] = current;
                    pending.push({distance[neighbor], neighbor});
                }
            }
        }
        if (distance[endIt->second] == infinity) { std::cout << "No route exists.\n"; return; }
        std::vector<int> path;
        for (int at = endIt->second; at != -1; at = previous[at]) path.push_back(at);
        std::reverse(path.begin(), path.end());
        std::cout << "Shortest route (cost " << distance[endIt->second] << "): ";
        for (std::size_t i = 0; i < path.size(); ++i)
            std::cout << (i ? " -> " : "") << names_[path[i]];
        std::cout << '\n';
    }

    void minimumNetwork() const {
        std::vector<Edge> sorted = edges_;
        std::vector<Edge> buffer(sorted.size());
        mergeSortEdges(sorted, buffer, 0, sorted.size());
        std::vector<int> parent(names_.size()), rank(names_.size(), 0);
        for (std::size_t i = 0; i < parent.size(); ++i) parent[i] = static_cast<int>(i);
        std::function<int(int)> findRoot = [&](int x) {
            if (parent[x] != x) parent[x] = findRoot(parent[x]);
            return parent[x];
        };
        double total = 0;
        std::size_t selected = 0;
        for (const auto& edge : sorted) {
            int a = findRoot(edge.from), b = findRoot(edge.to);
            if (a == b) continue;
            if (rank[a] < rank[b]) std::swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) ++rank[a];
            std::cout << names_[edge.from] << " -- " << names_[edge.to] << " (" << edge.cost << ")\n";
            total += edge.cost;
            ++selected;
        }
        if (names_.empty()) { std::cout << "No locations in the network.\n"; return; }
        if (selected + 1 < names_.size())
            std::cout << "Network is disconnected; listed a minimum spanning forest.\n";
        std::cout << "Total network cost: " << total << '\n';
    }
};

int main() {
    WeightedGraph deliveryRoutes;
    int choice = 0;
    while (choice != 6) {
        std::cout << "\nCOURIER DELIVERY ROUTES\n1 Add location  2 Add delivery connection"
                     "\n3 Reachable locations (BFS/DFS)  4 Shortest delivery route"
                     "\n5 Minimum-cost transport network  6 Exit\nChoice: ";
        if (!(std::cin >> choice)) return 0;
        if (choice == 1) {
            std::string name;
            std::cout << "Location name: "; std::getline(std::cin >> std::ws, name);
            deliveryRoutes.addLocation(name);
        } else if (choice == 2) {
            std::string from, to; double distance;
            std::cout << "From location: "; std::getline(std::cin >> std::ws, from);
            std::cout << "To location: "; std::getline(std::cin, to);
            std::cout << "Distance/cost: "; std::cin >> distance;
            deliveryRoutes.addConnection(from, to, distance);
        } else if (choice == 3) {
            std::string start; int mode;
            std::cout << "Starting location: "; std::getline(std::cin >> std::ws, start);
            std::cout << "1 BFS  2 DFS: "; std::cin >> mode;
            deliveryRoutes.traverse(start, mode == 2);
        } else if (choice == 4) {
            std::string from, to;
            std::cout << "Pickup location: "; std::getline(std::cin >> std::ws, from);
            std::cout << "Delivery location: "; std::getline(std::cin, to);
            deliveryRoutes.shortestPath(from, to);
        } else if (choice == 5) deliveryRoutes.minimumNetwork();
        else if (choice != 6) std::cout << "Invalid choice.\n";
    }
}
