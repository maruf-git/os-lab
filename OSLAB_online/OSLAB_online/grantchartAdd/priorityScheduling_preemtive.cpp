//preemtive
#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid, at, bt, rt, pr;
    int ct, wt, tat;
};

int main()
{
    int n;

    cout << "Enter Number of Processes: ";
    cin >> n;

    Process p[n];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "\nProcess P" << i + 1 << endl;
        cout << "Arrival Time : ";
        cin >> p[i].at;

        cout << "Burst Time   : ";
        cin >> p[i].bt;

        cout << "Priority     : ";
        cin >> p[i].pr;

        p[i].rt = p[i].bt;
    }

    int completed = 0;
    int time = 0;

    vector<int> gantt;
    vector<int> timeline;

    while (completed < n)
    {
        int idx = -1;
        int highest = 99999;

        // Find highest priority process
        for (int i = 0; i < n; i++)
        {
            if (p[i].at <= time && p[i].rt > 0)
            {
                if (p[i].pr < highest)
                {
                    highest = p[i].pr;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        // Gantt Chart
        if (gantt.empty() || gantt.back() != p[idx].pid)
        {
            gantt.push_back(p[idx].pid);
            timeline.push_back(time);
        }

        p[idx].rt--;
        time++;

        if (p[idx].rt == 0)
        {
            completed++;

            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
        }
    }

    timeline.push_back(time);

    // Gantt Chart
    cout << "\nGantt Chart\n";

    for (int i = 0; i < gantt.size(); i++)
        cout << "| P" << gantt[i] << " ";

    cout << "|\n";

    for (int i = 0; i < timeline.size(); i++)
        cout << timeline[i] << "\t";

    cout << endl;

    float avgWT = 0, avgTAT = 0;

    cout << "\n---------------------------------------------------------------------\n";
    cout << "PID\tAT\tBT\tPR\tCT\tWT\tTAT\n";
    cout << "---------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].pr << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    cout << "---------------------------------------------------------------------\n";

    cout << "\nAverage Waiting Time    = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    return 0;
}