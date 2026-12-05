#ifndef VENDOR_H
#define VENDOR_H

#include <string>
#include <vector>

// One vendor record
struct Vendor {
    int id;
    std::string name;
    int dues;      // in thousands
};

// whether vendor a must come before vendor b
typedef bool (*Rule)(const Vendor&, const Vendor&);

bool higherDuesFirst(const Vendor& a, const Vendor& b);
bool smallerIdFirst(const Vendor& a, const Vendor& b);

// Stable merge sort, O(n log n) time, O(n) extra space
void mergeSort(std::vector<Vendor>& v, Rule goesFirst);

// Binary search by ID 
int binarySearchById(const std::vector<Vendor>& v, int id);

void printAll(const std::vector<Vendor>& v);

#endif
