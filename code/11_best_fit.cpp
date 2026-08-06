// ============================================================
// Memory Management : Best Fit Allocation
// ------------------------------------------------------------
// Idea : For each process, search ALL free blocks and
//        allocate it to the SMALLEST block that is still big
//        enough to hold it. This minimizes wasted space per
//        allocation, though it can leave many tiny leftover
//        fragments over time.
//
// Steps:
//   1. For each process:
//        a. Scan every block that can fit the process.
//        b. Among those, choose the one with the SMALLEST
//           remaining size (least leftover space).
//        c. Allocate and reduce that block's remaining size.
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

    vector<int> allocation(numProcesses, -1);
    vector<int> remaining = blockSize;

    for (int i = 0; i < numProcesses; i++) {
        int bestIdx = -1;

        for (int j = 0; j < numBlocks; j++) {
            if (remaining[j] >= processSize[i]) {
                // choose the block that leaves the least leftover space
                if (bestIdx == -1 || remaining[j] < remaining[bestIdx])
                    bestIdx = j;
            }
        }

        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            remaining[bestIdx] -= processSize[i];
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
