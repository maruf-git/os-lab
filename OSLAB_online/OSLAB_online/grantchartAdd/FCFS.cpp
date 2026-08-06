#include <iostream>
#include <algorithm>
using namespace std;

struct Process
{
    int pid;
    int at;
    int bt;
    int ct;
    int wt;
    int tat;
};

bool compare(Process a, Process b)
{
    return a.at < b.at;
}

int main()
{
    int n;

    cout << "Enter Number of Processes: ";
    cin >> n;

    Process p[n];

    // Input
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "\nProcess P" << i + 1 << endl;
        cout << "Arrival Time : ";
        cin >> p[i].at;

        cout << "Burst Time   : ";
        cin >> p[i].bt;
    }

    // Sort according to Arrival Time
    sort(p, p + n, compare);

    int time = 0;

    cout << "\nGantt Chart\n";
    cout << "|";

    // Completion Time
    for (int i = 0; i < n; i++)
    {
        if (time < p[i].at)
            time = p[i].at;

        time += p[i].bt;

        p[i].ct = time;

        cout << " P" << p[i].pid << " |";
    }

    cout << endl;

    // Time Line
    time = 0;

    for (int i = 0; i < n; i++)
    {
        if (time < p[i].at)
            time = p[i].at;

        cout << time << "\t";

        time += p[i].bt;
    }

    cout << time << endl;

    float avgWT = 0;
    float avgTAT = 0;

    // WT & TAT
    for (int i = 0; i < n; i++)
    {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    cout << "\n-------------------------------------------------------------\n";
    cout << "PID\tAT\tBT\tCT\tWT\tTAT\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;
    }

    cout << "-------------------------------------------------------------\n";

    cout << "\nAverage Waiting Time    = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    return 0;
}