//non-preemptive Priority scheduling algorithm ar smmall value of priority is given to the process with highest priority
#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int pid, at, bt, pr;
    int ct, wt, tat;
    bool completed;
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

        p[i].completed = false;
    }

    int time = 0;
    int completed = 0;

    vector<int> gantt;
    vector<int> timeline;

    float avgWT = 0, avgTAT = 0;

    while (completed < n)
    {
        int idx = -1;
        int highest = 99999;

        for (int i = 0; i < n; i++)
        {
            if (!p[i].completed && p[i].at <= time)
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

        gantt.push_back(p[idx].pid);
        timeline.push_back(time);

        time += p[idx].bt;

        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;

        avgWT += p[idx].wt;
        avgTAT += p[idx].tat;

        p[idx].completed = true;
        completed++;
    }

    timeline.push_back(time);

    cout << "\nGantt Chart\n";

    for (int i = 0; i < gantt.size(); i++)
        cout << "| P" << gantt[i] << " ";

    cout << "|\n";

    for (int i = 0; i < timeline.size(); i++)
        cout << timeline[i] << "\t";

    cout << endl;

    cout << "\n---------------------------------------------------------------\n";
    cout << "PID\tAT\tBT\tPR\tCT\tWT\tTAT\n";
    cout << "---------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].pr << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;
    }

    cout << "---------------------------------------------------------------\n";

    cout << "\nAverage Waiting Time    = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    return 0;
}