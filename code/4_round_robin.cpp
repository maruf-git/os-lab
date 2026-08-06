// ============================================================
// CPU Scheduling : Round Robin (RR)
// ------------------------------------------------------------
// Idea : Every process gets the CPU for a fixed time slice
//        called the "time quantum". If it doesn't finish in
//        that slice, it goes to the back of the ready queue
//        and waits for its next turn.
//
// Steps:
//   1. Sort processes by arrival time.
//   2. Keep a ready queue of process indices.
//   3. At each step, pop the front process, run it for
//      min(remaining burst, quantum) units.
//   4. While it runs, any newly arrived processes are added
//      to the queue BEFORE the current process is re-queued
//      (this is the standard convention).
//   5. If the process still has remaining burst, push it
//      back to the end of the queue; otherwise mark it
//      complete and record its completion time.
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
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter arrival time and burst time for process P" << p[i].id << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].remaining = p[i].burst;
    }

    cout << "Enter time quantum: ";
    cin >> quantum;

    // Sort by arrival time so we can add processes to the queue in order
    sort(p.begin(), p.end(), [](const Process &a, const Process &b) {
        return a.arrival < b.arrival;
    });

    queue<int> readyQueue;     // stores indices into vector p
    vector<bool> inQueue(n, false);

    int currentTime = 0, completed = 0, nextArrival = 0;

    // Start by bringing in the first process (queue must not be empty)
    readyQueue.push(0);
    inQueue[0] = true;
    nextArrival = 1;
    currentTime = p[0].arrival;

    while (completed < n) {
        int idx = readyQueue.front();
        readyQueue.pop();

        // CPU may need to idle-jump if this process arrives later
        if (currentTime < p[idx].arrival)
            currentTime = p[idx].arrival;

        int execTime = min(quantum, p[idx].remaining);
        currentTime += execTime;
        p[idx].remaining -= execTime;

        // Add every process that has arrived by "currentTime" (except idx itself)
        while (nextArrival < n && p[nextArrival].arrival <= currentTime) {
            readyQueue.push(nextArrival);
            inQueue[nextArrival] = true;
            nextArrival++;
        }

        if (p[idx].remaining > 0) {
            // Not finished yet -> goes to the back of the queue
            readyQueue.push(idx);
        } else {
            // Finished
            p[idx].completion = currentTime;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }

        // If the ready queue becomes empty but processes are still left,
        // bring in the next process that hasn't arrived yet.
        if (readyQueue.empty() && nextArrival < n) {
            readyQueue.push(nextArrival);
            inQueue[nextArrival] = true;
            currentTime = max(currentTime, p[nextArrival].arrival);
            nextArrival++;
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
