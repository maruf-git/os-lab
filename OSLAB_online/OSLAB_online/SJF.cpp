//non_ preemptive SJF scheduling algorithm
#include <iostream>
using namespace std;

struct Process
{
    int pid, at, bt, ct, wt, tat;
    bool completed;
};

int main()
{
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "\nProcess P" << i + 1 << endl;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;

        p[i].completed = false;
    }

    int currentTime = 0;
    int completed = 0;

    float avgWT = 0, avgTAT = 0;

    while (completed < n)
    {
        int idx = -1;
        int minBT = 99999;

        // Find shortest job among arrived processes
        for (int i = 0; i < n; i++)
        {
            if (!p[i].completed && p[i].at <= currentTime)
            {
                if (p[i].bt < minBT)
                {
                    minBT = p[i].bt;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            currentTime++;
        }
        else
        {
            currentTime += p[idx].bt;

            p[idx].ct = currentTime;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            avgWT += p[idx].wt;
            avgTAT += p[idx].tat;

            p[idx].completed = true;
            completed++;
        }
    }

    cout << "\nPID\tAT\tBT\tCT\tWT\tTAT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;
    }

    cout << "\nAverage Waiting Time = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    return 0;
}