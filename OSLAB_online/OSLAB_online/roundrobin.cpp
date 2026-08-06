#include <iostream>
#include <queue>
using namespace std;

struct Process
{
    int pid, at, bt, rt;
    int ct, wt, tat;
};

int main()
{
    int n, tq;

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

        p[i].rt = p[i].bt;
    }

    cout << "\nEnter Time Quantum: ";
    cin >> tq;

    // Sort by Arrival Time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (p[i].at > p[j].at)
            {
                Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    queue<int> q;
    bool visited[n] = {false};

    int time = 0, completed = 0;

    q.push(0);
    visited[0] = true;

    while (completed < n)
    {
        if (q.empty())
        {
            time++;

            for (int i = 0; i < n; i++)
            {
                if (!visited[i] && p[i].at <= time)
                {
                    q.push(i);
                    visited[i] = true;
                }
            }
            continue;
        }

        int i = q.front();
        q.pop();

        if (time < p[i].at)
            time = p[i].at;

        if (p[i].rt > tq)
        {
            p[i].rt -= tq;
            time += tq;
        }
        else
        {
            time += p[i].rt;
            p[i].rt = 0;

            p[i].ct = time;
            p[i].tat = p[i].ct - p[i].at;
            p[i].wt = p[i].tat - p[i].bt;

            completed++;
        }

        // Add newly arrived processes
        for (int j = 0; j < n; j++)
        {
            if (!visited[j] && p[j].at <= time)
            {
                q.push(j);
                visited[j] = true;
            }
        }

        // Reinsert current process if not finished
        if (p[i].rt > 0)
            q.push(i);
    }

    float avgWT = 0, avgTAT = 0;

    cout << "\nPID\tAT\tBT\tCT\tWT\tTAT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].wt << "\t"
             << p[i].tat << endl;

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    cout << "\nAverage Waiting Time = " << avgWT / n << endl;
    cout << "Average Turnaround Time = " << avgTAT / n << endl;

    return 0;
}