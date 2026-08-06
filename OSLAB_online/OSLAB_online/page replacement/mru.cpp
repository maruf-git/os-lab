#include <iostream>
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

    // Initialize frames
    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    int pageFault = 0;

    for (int i = 0; i < n; i++)
    {
        bool found = false;

        // Check page hit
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

            // Check for empty frame
            bool placed = false;
            for (int j = 0; j < frames; j++)
            {
                if (frame[j] == -1)
                {
                    frame[j] = pages[i];
                    placed = true;
                    break;
                }
            }

            // Replace Most Recently Used page
            if (!placed)
            {
                int mruIndex = -1;
                int mostRecent = -1;

                for (int j = 0; j < frames; j++)
                {
                    int k;
                    for (k = i - 1; k >= 0; k--)
                    {
                        if (frame[j] == pages[k])
                            break;
                    }

                    if (k > mostRecent)
                    {
                        mostRecent = k;
                        mruIndex = j;
                    }
                }

                frame[mruIndex] = pages[i];
            }
        }

        // Display frame contents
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