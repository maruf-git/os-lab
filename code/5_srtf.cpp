// ============================================================
// CPU Scheduling : Shortest Remaining Time First (SRTF)
// ------------------------------------------------------------
// This is the PREEMPTIVE version of SJF.
//
// Idea : At every unit of time, look at all processes that
//        have arrived and are not finished. Run whichever one
//        currently has the SMALLEST remaining burst time. If a
//        new process arrives with a smaller remaining time, it
//        immediately preempts (interrupts) the running one.
//
// Steps (simple time-unit simulation - easy to follow):
//   1. For t = 0, 1, 2, ... until all processes finish:
//        a. Among arrived & unfinished processes, find the
//           one with minimum remaining time.
//        b. Execute it for 1 unit of time (remaining--).
//        c. If its remaining time becomes 0, record its
//           completion time.
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion = 0;
    int turnaround = 0;
    int waiting = 0;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    int totalBurst = 0;
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter arrival time and burst time for process P" << p[i].id << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].remaining = p[i].burst;
        totalBurst += p[i].burst;
    }

    int completed = 0, currentTime = 0;

    // Simulate the CPU one time unit at a time until every process is done
    while (completed < n) {
        int idx = -1;
        int minRemaining = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && p[i].remaining > 0) {
                if (p[i].remaining < minRemaining) {
                    minRemaining = p[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // CPU idle, nothing has arrived yet
            currentTime++;
            continue;
        }

        p[idx].remaining--;
        currentTime++;

        if (p[idx].remaining == 0) {
            p[idx].completion = currentTime;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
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
