#include <iostream>
using namespace std;

void bestFit(int blockSize[], int m, int processSize[], int n)
{
    int allocation[n];

    // Initially no process is allocated
    for (int i = 0; i < n; i++)
        allocation[i] = -1;

    // Allocate each process
    for (int i = 0; i < n; i++)
    {
        int bestIdx = -1;

        // Find the best fit block
        for (int j = 0; j < m; j++)
        {
            if (blockSize[j] >= processSize[i])
            {
                if (bestIdx == -1 || blockSize[j] < blockSize[bestIdx])
                    bestIdx = j;
            }
        }

        // If suitable block found
        if (bestIdx != -1)
        {
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
        }
    }

    // Display Result
    cout << "\nProcess No.\tProcess Size\tBlock No.\n";
    for (int i = 0; i < n; i++)
    {
        cout << i + 1 << "\t\t" << processSize[i] << "\t\t";

        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";

        cout << endl;
    }
}

int main()
{
    int m, n;

    cout << "Enter number of memory blocks: ";
    cin >> m;

    int blockSize[m];
    cout << "Enter block sizes:\n";
    for (int i = 0; i < m; i++)
        cin >> blockSize[i];

    cout << "Enter number of processes: ";
    cin >> n;

    int processSize[n];
    cout << "Enter process sizes:\n";
    for (int i = 0; i < n; i++)
        cin >> processSize[i];

    bestFit(blockSize, m, processSize, n);

    return 0;
}