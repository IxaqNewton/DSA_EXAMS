#include "vendor.h"
#include <iostream>
using namespace std;

bool higherDuesFirst(const Vendor& a, const Vendor& b) { return a.dues > b.dues; }
bool smallerIdFirst(const Vendor& a, const Vendor& b)  { return a.id < b.id; }

namespace {

// Merge two sorted halves
void mergeHalves(vector<Vendor>& v, vector<Vendor>& tmp,
                 int lo, int mid, int hi, Rule goesFirst) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        // Take from the right ONLY if it must strictly come first.
        // On a tie we take from the left, which keeps the sort STABLE.
        if (goesFirst(v[j], v[i])) tmp[k++] = v[j++];
        else                       tmp[k++] = v[i++];
    }
    while (i <= mid) tmp[k++] = v[i++];
    while (j <= hi)  tmp[k++] = v[j++];
    for (k = lo; k <= hi; k++) v[k] = tmp[k];
}

void mergeSortPart(vector<Vendor>& v, vector<Vendor>& tmp,
                   int lo, int hi, Rule goesFirst) {
    if (lo >= hi) return;               // 0 or 1 record already sorted
    int mid = lo + (hi - lo) / 2;
    mergeSortPart(v, tmp, lo, mid, goesFirst);
    mergeSortPart(v, tmp, mid + 1, hi, goesFirst);
    mergeHalves(v, tmp, lo, mid, hi, goesFirst);
}

} // end of private helpers

void mergeSort(vector<Vendor>& v, Rule goesFirst) {
    if (v.size() < 2) return;           // empty register no crash
    vector<Vendor> tmp(v.size());       // helper space
    mergeSortPart(v, tmp, 0, (int)v.size() - 1, goesFirst);
}

int binarySearchById(const vector<Vendor>& v, int id) {
    int lo = 0, hi = (int)v.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (v[mid].id == id)      return mid;
        else if (v[mid].id < id)  lo = mid + 1;
        else                      hi = mid - 1;
    }
    return -1;                          // not found 
}

void printAll(const vector<Vendor>& v) {
    if (v.empty()) { cout << "(register is empty)\n"; return; }
    for (const Vendor& x : v)
        cout << x.id << "  " << x.name << "  " << x.dues << "\n";
}
