#include <iostream>
#include <string>
#include "linked_stack.h"
#include "circular_queue.h"
using namespace std;

int main() {
    // remove from an empty boot
    try { Stack<string> s; s.pop(); }
    catch (const runtime_error& e) { cout << "Test 1 OK: " << e.what() << "\n"; }

    // LIFO order 
    {
        Stack<string> boot;
        boot.push("P1"); boot.push("P2"); boot.push("P3"); boot.push("P4");
        cout << "Test 2: removed " << boot.pop() << ", " << boot.pop() << "\n";
        boot.push("P5");
        cout << "        boot (bottom to top): ";
        boot.printBottomToTop();
        cout << "\n";
    }

    // top does not remove
    {
        Stack<int> s; s.push(7);
        cout << "Test 3: top = " << s.top() << ", size = " << s.size() << "\n";
    }

    // full line, FIFO, wrap-around
    Queue<char> q(4);
    q.enqueue('A'); q.enqueue('B'); q.enqueue('C');
    cout << "Test 5: " << q.dequeue() << " boards first\n";       // A
    q.enqueue('D'); q.enqueue('E');                                // D, E wrap round
    cout << "Test 4: join F -> " << (q.enqueue('F') ? "joined" : "refused (full)") << "\n";
    cout << "Test 6: order now ";
    while (!q.empty()) cout << q.dequeue() << " ";                 // B C D E
    cout << "\n";

    // remove from an empty line
    try { q.dequeue(); }
    catch (const runtime_error& e) { cout << "Test 7 OK: " << e.what() << "\n"; }

    // memory freed
    {
        Stack<int> s;
        for (int i = 0; i < 1000; i++) s.push(i);
        cout << "Nodes alive before: " << liveNodes << "\n";       // 1000
    }                                                              // destructor runs here
    cout << "Nodes alive after:  " << liveNodes << "\n";           // 0 means all freed
    return 0;
}
