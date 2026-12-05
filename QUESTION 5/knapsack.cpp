#include "knapsack.h"
#include <algorithm>
using namespace std;

vector<vector<int>> buildTable(const vector<Consignment>& items, int capacity) {
    int n = (int)items.size();
    if (capacity < 0) capacity = 0;
    vector<vector<int>> table(n + 1, vector<int>(capacity + 1, 0)); // row 0 and column 0 stay 0

    for (int i = 1; i <= n; i++) {
        int wt  = items[i - 1].weight;
        int val = items[i - 1].value;
        for (int w = 0; w <= capacity; w++) {
            table[i][w] = table[i - 1][w];                    // option 1: leave it
            if (wt >= 0 && wt <= w) {                         // option 2: load it (if it fits)
                int loaded = val + table[i - 1][w - wt];
                if (loaded > table[i][w]) table[i][w] = loaded;
            }
        }
    }
    return table;
}

Result loadTruck(const vector<Consignment>& items, int capacity) {
    Result r;
    if (capacity < 0) capacity = 0;
    int n = (int)items.size();

    vector<vector<int>> table = buildTable(items, capacity);
    r.bestValue = table[n][capacity];            // works for n = 0 too (answer 0)

    // Trace back from the bottom-right cell to find which consignments were loaded
    int w = capacity;
    for (int i = n; i >= 1; i--) {
        if (table[i][w] != table[i - 1][w]) {    // value changed, so item i was loaded
            r.chosen.push_back(i - 1);
            w -= items[i - 1].weight;
        }
    }
    reverse(r.chosen.begin(), r.chosen.end());   // read as A, B, C...
    return r;
}
