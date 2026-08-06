// ============================================================
// Memory Management : First Fit Allocation
// ------------------------------------------------------------
// Idea : For each process (in the order given), scan the
//        memory blocks from the beginning and allocate the
//        process to the FIRST block that is large enough to
//        hold it. This is simple and fast, though it can
//        leave many small unusable blocks near the start.
//
// Steps:
//   1. For each process:
//        a. Scan blocks in order.
//        b. Allocate to the first free block whose size >=
//           process size.
//        c. Reduce that block's remaining size by the amount
//           used (or mark it fully used, depending on model).
//           Here we simply track how much of a block is left.
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int main() {
    int numBlocks, numProcesses;

    cout << "Enter number of memory blocks: ";
    cin >> numBlocks;
    vector<int> blockSize(numBlocks);
    cout << "Enter size of each block:\n";
    for (int i = 0; i < numBlocks; i++) {
        cout << "Block " << i + 1 << ": ";
        cin >> blockSize[i];
    }

    cout << "Enter number of processes: ";
    cin >> numProcesses;
    vector<int> processSize(numProcesses);
    cout << "Enter size of each process:\n";
    for (int i = 0; i < numProcesses; i++) {
        cout << "Process " << i + 1 << ": ";
        cin >> processSize[i];
    }

    vector<int> allocation(numProcesses, -1);   // block allocated to each process
    vector<int> remaining = blockSize;          // remaining free space in each block

    for (int i = 0; i < numProcesses; i++) {
        for (int j = 0; j < numBlocks; j++) {
            if (remaining[j] >= processSize[i]) {
                allocation[i] = j;
                remaining[j] -= processSize[i];   // block shrinks by used amount
                break;                             // stop at the FIRST fit
            }
        }
    }

    // Output the allocation table
    cout << "\nProcess\tSize\tBlock Allocated\n";
    for (int i = 0; i < numProcesses; i++) {
        cout << "P" << i + 1 << "\t" << processSize[i] << "\t";
        if (allocation[i] != -1)
            cout << "Block " << allocation[i] + 1 << " (size " << blockSize[allocation[i]] << ")\n";
        else
            cout << "Not Allocated\n";
    }

    return 0;
}
