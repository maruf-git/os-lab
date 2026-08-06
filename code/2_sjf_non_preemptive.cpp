// ============================================================
// CPU Scheduling : Shortest Job First (SJF) - Non Preemptive
// ------------------------------------------------------------
// Idea : Among all the processes that have ARRIVED, always
//        pick the one with the SMALLEST burst time to run
//        next. Once picked, it runs to completion (no
//        preemption).
//
// Steps:
//   1. Repeat until all processes are done:
//        a. Look at all processes that have arrived by the
//           current time and are not finished yet.
//        b. Pick the one with the smallest burst time
//           (earliest arrival breaks ties).
//        c. Run it fully, advance the clock.
//   2. If no process has arrived yet, move clock forward to
//      the next arrival time (CPU idle).
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int completion = 0;
    int turnaround = 0;
    int waiting = 0;
    bool done = false;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter arrival time and burst time for process P" << p[i].id << ": ";
        cin >> p[i].arrival >> p[i].burst;
    }

    int completed = 0, currentTime = 0;

    while (completed < n) {
        int idx = -1;          // index of the chosen process
        int minBurst = INT_MAX;

        // Find the shortest job among the ones that have arrived
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= currentTime) {
                if (p[i].burst < minBurst ||
                   (p[i].burst == minBurst && p[i].arrival < p[idx].arrival)) {
                    minBurst = p[i].burst;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process has arrived yet -> CPU idle, jump to next arrival
            currentTime++;
            continue;
        }

        // Run the chosen process to completion
        currentTime += p[idx].burst;
        p[idx].completion = currentTime;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        p[idx].done = true;
        completed++;
    }

    // Output the result table
    double totalWT = 0, totalTAT = 0;
    cout << "\nPID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n";
    for (auto &pr : p) {
        cout << "P" << pr.id << "\t" << pr.arrival << "\t" << pr.burst << "\t"
             << pr.completion << "\t\t" << pr.turnaround << "\t\t" << pr.waiting << "\n";
        totalWT += pr.waiting;
        totalTAT += pr.turnaround;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time    = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";

    return 0;
}
