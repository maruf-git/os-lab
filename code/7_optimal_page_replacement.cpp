// ============================================================
// Page Replacement : Optimal Page Replacement (OPT)
// ------------------------------------------------------------
// Idea : When a page fault occurs and memory is full, replace
//        the page that will NOT be used for the LONGEST time
//        in the future (or never used again). This gives the
//        minimum possible number of page faults, but requires
//        knowing the future reference string in advance -
//        that's why it's mainly used as a theoretical
//        benchmark.
//
// Steps:
//   1. For every page in the reference string:
//        a. If already in memory -> HIT.
//        b. Else -> PAGE FAULT.
//             - If a free frame exists, use it.
//             - Otherwise, for each page currently in memory,
//               find the index of its NEXT use in the
//               remaining reference string (infinity if never
//               used again). Evict the page with the farthest
//               (or no) next use.
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, frameCount;
    cout << "Enter number of pages in reference string: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter the reference string (page numbers): ";
    for (int i = 0; i < n; i++) cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frameCount;

    vector<int> frames;               // pages currently in memory
    int pageFaults = 0;

    cout << "\nStep\tPage\tFrames\t\tStatus\n";
    for (int i = 0; i < n; i++) {
        int page = pages[i];
        string status;

        bool hit = find(frames.begin(), frames.end(), page) != frames.end();

        if (hit) {
            status = "HIT";
        } else {
            status = "PAGE FAULT";
            pageFaults++;

            if ((int)frames.size() < frameCount) {
                frames.push_back(page);
            } else {
                // Find the page in memory that is used farthest in the future
                int evictIdx = -1;
                int farthest = -1;

                for (int f = 0; f < (int)frames.size(); f++) {
                    int nextUse = INT_MAX;   // assume never used again
                    for (int j = i + 1; j < n; j++) {
                        if (pages[j] == frames[f]) {
                            nextUse = j;
                            break;
                        }
                    }
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        evictIdx = f;
                    }
                }
                frames[evictIdx] = page;
            }
        }

        cout << i + 1 << "\t" << page << "\t";
        for (int f : frames) cout << f << " ";
        cout << "\t\t" << status << "\n";
    }

    cout << "\nTotal Page Faults = " << pageFaults << "\n";
    return 0;
}
