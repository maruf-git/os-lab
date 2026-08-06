// ============================================================
// Page Replacement : Most Recently Used (MRU)
// ------------------------------------------------------------
// Idea : When a page fault occurs and memory is full, replace
//        the page that was used MOST RECENTLY (the opposite of
//        LRU). The reasoning is: a page that was JUST used is
//        assumed unlikely to be needed again immediately
//        (useful for certain access patterns, e.g. scanning a
//        file sequentially).
//
// Steps:
//   1. For every page in the reference string:
//        a. If already in memory -> HIT, just update its
//           "last used" time.
//        b. Else -> PAGE FAULT.
//             - If a free frame exists, use it.
//             - Otherwise, evict the page whose last used
//               time is the LARGEST (most recently used).
//        c. Record the current step as this page's last
//           used time.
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

    vector<int> frames;                    // pages currently in memory
    unordered_map<int, int> lastUsed;      // page -> last used step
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
                // Find the most recently used page in memory
                int evictIdx = 0;
                for (int f = 1; f < (int)frames.size(); f++) {
                    if (lastUsed[frames[f]] > lastUsed[frames[evictIdx]])
                        evictIdx = f;
                }
                frames[evictIdx] = page;
            }
        }

        lastUsed[page] = i;   // update most recent usage time

        cout << i + 1 << "\t" << page << "\t";
        for (int f : frames) cout << f << " ";
        cout << "\t\t" << status << "\n";
    }

    cout << "\nTotal Page Faults = " << pageFaults << "\n";
    return 0;
}
