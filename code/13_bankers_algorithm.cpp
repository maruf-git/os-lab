// ============================================================
// Deadlock Avoidance : Banker's Algorithm (Safety Algorithm)
// ------------------------------------------------------------
// Idea : The system checks, before granting resources, whether
//        there EXISTS at least one order (a "safe sequence")
//        in which all processes could finish without leading
//        to a deadlock, assuming each process may eventually
//        ask for up to its declared MAXIMUM need.
//
// Inputs:
//   - Allocation[i][j] : resources of type j currently held
//                         by process i.
//   - Max[i][j]        : maximum resources of type j that
//                         process i may ever need.
//   - Available[j]     : resources of type j currently free.
//
// Derived:
//   - Need[i][j] = Max[i][j] - Allocation[i][j]
//                  (still required by process i)
//
// Steps (Safety Algorithm):
//   1. Work = Available ; Finish[i] = false for all i.
//   2. Find a process i such that:
//        Finish[i] == false  AND  Need[i] <= Work (all types).
//      If no such process exists, go to step 4.
//   3. Process i can finish: assume it finishes and returns
//      its resources -> Work += Allocation[i]; Finish[i]=true.
//      Add i to the safe sequence. Go back to step 2.
//   4. If Finish[i] == true for all i, the system is in a SAFE
//      state, and the safe sequence found is a valid order.
//      Otherwise, the system is UNSAFE (deadlock may occur).
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int main() {
    int numProcesses, numResources;

    cout << "Enter number of processes: ";
    cin >> numProcesses;
    cout << "Enter number of resource types: ";
    cin >> numResources;

    vector<vector<int>> allocation(numProcesses, vector<int>(numResources));
    vector<vector<int>> maxNeed(numProcesses, vector<int>(numResources));
    vector<int> available(numResources);

    cout << "\nEnter Allocation matrix (" << numProcesses << " x " << numResources << "):\n";
    for (int i = 0; i < numProcesses; i++) {
        cout << "Process P" << i << ": ";
        for (int j = 0; j < numResources; j++)
            cin >> allocation[i][j];
    }

    cout << "\nEnter Maximum matrix (" << numProcesses << " x " << numResources << "):\n";
    for (int i = 0; i < numProcesses; i++) {
        cout << "Process P" << i << ": ";
        for (int j = 0; j < numResources; j++)
            cin >> maxNeed[i][j];
    }

    cout << "\nEnter Available resources vector: ";
    for (int j = 0; j < numResources; j++)
        cin >> available[j];

    // Compute Need matrix = Max - Allocation
    vector<vector<int>> need(numProcesses, vector<int>(numResources));
    for (int i = 0; i < numProcesses; i++)
        for (int j = 0; j < numResources; j++)
            need[i][j] = maxNeed[i][j] - allocation[i][j];

    vector<int> work = available;          // working copy of available resources
    vector<bool> finish(numProcesses, false);
    vector<int> safeSequence;

    int processesFinished = 0;
    while (processesFinished < numProcesses) {
        bool foundProcess = false;

        for (int i = 0; i < numProcesses; i++) {
            if (finish[i]) continue;

            // check if Need[i] <= Work for every resource type
            bool canRun = true;
            for (int j = 0; j < numResources; j++) {
                if (need[i][j] > work[j]) {
                    canRun = false;
                    break;
                }
            }

            if (canRun) {
                // process i can finish -> release its allocated resources
                for (int j = 0; j < numResources; j++)
                    work[j] += allocation[i][j];

                finish[i] = true;
                safeSequence.push_back(i);
                processesFinished++;
                foundProcess = true;
            }
        }

        if (!foundProcess) break;   // no process could proceed -> stop, system unsafe
    }

    // Result
    if (processesFinished == numProcesses) {
        cout << "\nSystem is in a SAFE state.\nSafe Sequence: ";
        for (int i = 0; i < (int)safeSequence.size(); i++) {
            cout << "P" << safeSequence[i];
            if (i != (int)safeSequence.size() - 1) cout << " -> ";
        }
        cout << "\n";
    } else {
        cout << "\nSystem is in an UNSAFE state (deadlock may occur).\n";
    }

    return 0;
}
