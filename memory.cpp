#include <iostream>
#include <list>
#include <iterator>
#include <cstdlib>
using namespace std;

const int TOTAL = 1000;               // total memory (KB)
struct Block { int start, size, pid; };   // pid 0 = free
list<Block> mem = {{0, TOTAL, 0}};

void showMemory() {
    cout << "\nStart\tSize\tStatus\n";
    for (auto &b : mem) {
        cout << b.start << "\t" << b.size << "\t";
        if (b.pid == 0) cout << "Free\n";
        else cout << "P" << b.pid << "\n";
    }
}

list<Block>::iterator findProcess(int pid) {
    for (auto it = mem.begin(); it != mem.end(); ++it)
        if (it->pid == pid) return it;
    return mem.end();
}

// 1. Memory Allocation (First Fit)
void allocateMemory(int pid, int size) {
    if (pid <= 0 || size <= 0) { cout << "Invalid input\n"; return; }
    if (findProcess(pid) != mem.end()) { cout << "Process already exists\n"; return; }
    for (auto it = mem.begin(); it != mem.end(); ++it) {
        if (it->pid == 0 && it->size >= size) {
            if (it->size > size)
                mem.insert(next(it), {it->start + size, it->size - size, 0});
            it->size = size;
            it->pid = pid;
            cout << "Memory allocated to P" << pid << " at address " << it->start << "\n";
            return;
        }
    }
    cout << "Not enough memory\n";
}

// 2. Memory Protection (Base and Limit check)
void protectMemory(int pid, int address) {
    auto it = findProcess(pid);
    if (pid <= 0 || it == mem.end()) { cout << "Process not found\n"; return; }
    cout << "Base = " << it->start << ", Limit = " << it->size << "\n";
    if (address >= it->start && address < it->start + it->size)
        cout << "Access Granted\n";
    else
        cout << "Access Denied: Protection Fault!\n";
}

// 3. Memory Deallocation (free blocks are merged)
void deallocateMemory(int pid) {
    auto it = findProcess(pid);
    if (pid <= 0 || it == mem.end()) { cout << "Process not found\n"; return; }
    it->pid = 0;
    auto nx = next(it);
    if (nx != mem.end() && nx->pid == 0) { it->size += nx->size; mem.erase(nx); }
    if (it != mem.begin()) {
        auto pr = prev(it);
        if (pr->pid == 0) { pr->size += it->size; mem.erase(it); }
    }
    cout << "Memory of P" << pid << " deallocated\n";
}

int readNumber(const char *msg) {
    int x;
    cout << msg;
    if (!(cin >> x)) { cout << "\nInvalid input, program closed\n"; exit(0); }
    return x;
}

int main() {
    while (true) {
        cout << "\n=== MEMORY MANAGEMENT MODULE ===\n"
             << "1. Allocation\n2. Protection\n3. Deallocation\n4. Show Memory\n0. Exit\n";
        int choice = readNumber("Choice: ");
        if (choice == 0) break;
        if (choice == 4) { showMemory(); continue; }
        if (choice < 1 || choice > 3) { cout << "Wrong choice\n"; continue; }
        int pid = readNumber("Process ID: ");
        if (choice == 1) allocateMemory(pid, readNumber("Size (KB): "));
        else if (choice == 2) protectMemory(pid, readNumber("Address to access: "));
        else deallocateMemory(pid);
    }
}
