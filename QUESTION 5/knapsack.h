#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <string>
#include <vector>

struct Consignment {
    std::string name;
    int weight;     // tonnes 
    int value;      // relief points
};

struct Result {
    int bestValue;
    std::vector<int> chosen;     // positions of consignments to load
};

// table[i][w] = best value using the first i consignments with capacity w
std::vector<std::vector<int>> buildTable(const std::vector<Consignment>& items, int capacity);

// Best total value and the list of consignments to load
Result loadTruck(const std::vector<Consignment>& items, int capacity);

#endif
