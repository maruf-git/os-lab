#include <iostream>
#include <queue>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];
    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[frames];
    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    queue<int> q;
    int pageFault = 0;

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        // Check if page is already in frame
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] == pages[i])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            pageFault++;

            // Empty frame available
            bool placed = false;
            for (int j = 0; j < frames; j++)
            {
                if (frame[j] == -1)
                {
                    frame[j] = pages[i];
                    q.push(j);
                    placed = true;
                    break;
                }
            }

            // Replace oldest page
            if (!placed)
            {
                int idx = q.front();
                q.pop();

                frame[idx] = pages[i];
                q.push(idx);
            }
        }

        // Display frame status
        cout << "Page " << pages[i] << " -> ";
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] == -1)
                cout << "- ";
            else
                cout << frame[j] << " ";
        }
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << pageFault << endl;

    return 0;
}