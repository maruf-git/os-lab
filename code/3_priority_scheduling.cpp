// ============================================================
// CPU Scheduling : Priority Scheduling (Non Preemptive)
// ------------------------------------------------------------
// Idea : Among all the processes that have ARRIVED, always
//        pick the one with the HIGHEST priority (here we use
//        the common convention: SMALLER number = HIGHER
//        priority, e.g. priority 1 runs before priority 5).
//        Once picked, it runs to completion (no preemption).
//
// Steps:
//   1. Repeat until all processes are done:
//        a. Look at all processes that have arrived by the
//           current time and are not finished yet.
//        b. Pick the one with the smallest priority number
//           (earliest arrival breaks ties).
//        c. Run it fully, advance the clock.
//   2. If no process has arrived yet, move clock forward.
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int priority;   // smaller value = higher priority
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
        cout << "Enter arrival time, burst time and priority (smaller = higher priority) for P"
             << p[i].id << ": ";
        cin >> p[i].arrival >> p[i].burst >> p[i].priority;
    }

    int completed = 0, currentTime = 0;

    while (completed < n) {
        int idx = -1;

        // Find the highest priority process among the ones that have arrived
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= currentTime) {
                if (idx == -1 ||
                    p[i].priority < p[idx].priority ||
                   (p[i].priority == p[idx].priority && p[i].arrival < p[idx].arrival)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process has arrived yet -> CPU idle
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
    cout << "\nPID\tArrival\tBurst\tPriority\tCompletion\tTurnaround\tWaiting\n";
    for (auto &pr : p) {
        cout << "P" << pr.id << "\t" << pr.arrival << "\t" << pr.burst << "\t" << pr.priority
             << "\t\t" << pr.completion << "\t\t" << pr.turnaround << "\t\t" << pr.waiting << "\n";
        totalWT += pr.waiting;
        totalTAT += pr.turnaround;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time    = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";

    return 0;
}
