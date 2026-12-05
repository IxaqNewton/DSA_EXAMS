#include <iostream>
#include <vector>
#include "vendor.h"
using namespace std;

int main() {
    vector<Vendor> reg;                 // empty register test
    mergeSort(reg, higherDuesFirst);
    printAll(reg);
    cout << "Search in empty: " << binarySearchById(reg, 5) << "\n\n";

    reg = { {1,"Akello",45}, {2,"Babirye",20}, {3,"Ochieng",35}, {4,"Dembe",20},
            {5,"Ekwaru",50}, {6,"Faith",10},   {7,"Gulu",35},    {8,"Hassan",15} };

    mergeSort(reg, higherDuesFirst);    // highest to lowest
    cout << "Ranking:\n";
    printAll(reg);

    vector<Vendor> byId = reg;          // second copy
    int pos = binarySearchById(byId, 7);
    if (pos != -1) cout << "\nFound ID 7: " << byId[pos].name << "\n";
    cout << "ID 99 -> " << binarySearchById(byId, 99) << " (not found)\n";
    return 0;
}
