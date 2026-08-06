// ============================================================
// CPU Scheduling : First Come First Serve (FCFS)
// ------------------------------------------------------------
// Idea : Processes are executed strictly in the order they
//        arrive. There is no preemption - once a process
//        starts running it keeps the CPU till it finishes.
//
// Steps:
//   1. Sort processes by arrival time.
//   2. The CPU stays idle until the first process arrives.
//   3. Each process starts right after the previous one ends
//      (or at its own arrival time, whichever is later).
//   4. completion time (CT) = start time + burst time
//      turnaround time (TAT) = CT - arrival time
//      waiting time (WT)     = TAT - burst time
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int completion;
    int turnaround;
    int waiting;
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

    // Step 1: sort processes by arrival time (FCFS order)
    sort(p.begin(), p.end(), [](const Process &a, const Process &b) {
        return a.arrival < b.arrival;
    });

    int currentTime = 0;
    for (int i = 0; i < n; i++) {
        // if CPU is idle before this process arrives, jump forward
        if (currentTime < p[i].arrival)
            currentTime = p[i].arrival;

        currentTime += p[i].burst;           // process runs completely
        p[i].completion = currentTime;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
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
