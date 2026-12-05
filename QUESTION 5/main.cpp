#include <iostream>
#include <iomanip>
#include <vector>
#include "knapsack.h"
using namespace std;

void report(const vector<Consignment>& items, int capacity) {
    Result r = loadTruck(items, capacity);
    cout << "Capacity " << capacity << ": best value = " << r.bestValue << "\n";
    if (r.chosen.empty()) cout << "  Nothing loaded\n";
    int totalW = 0;
    for (int idx : r.chosen) {
        cout << "  Load " << items[idx].name << " (" << items[idx].weight
             << " t, " << items[idx].value << " pts)\n";
        totalW += items[idx].weight;
    }
    cout << "  Total weight = " << totalW << "\n\n";
}

int main() {
    vector<Consignment> items = {
        {"A Maize flour", 6, 30}, {"B Blankets", 3, 14},
        {"C Medical kits", 4, 16}, {"D Water tablets", 2, 9}
    };
    report(items, 10);                               // main case

    vector<vector<int>> t = buildTable(items, 10);
    cout << "DP table (rows = consignments considered, columns = capacity 0..10)\n";
    for (size_t i = 0; i < t.size(); i++) {
        for (int v : t[i]) cout << setw(4) << v;
        cout << "\n";
    }
    cout << "\n";

    vector<Consignment> withHeavy = items;
    withHeavy.push_back({"E Generator", 12, 100});   // heavier than the truck
    report(withHeavy, 10);

    report(vector<Consignment>(), 10);               // no consignments
    report(items, 0);                                // zero capacity
    return 0;
}
