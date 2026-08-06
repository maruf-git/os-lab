// ============================================================
// Page Replacement : FIFO (First In First Out)
// ------------------------------------------------------------
// Idea : Keep the pages currently in memory in a queue, in the
//        order they were loaded. When a page fault happens and
//        memory (frames) is full, remove the page that has
//        been in memory the LONGEST (front of the queue).
//
// Steps:
//   1. For every page in the reference string:
//        a. If the page is already in a frame -> HIT, do
//           nothing.
//        b. If it's not in memory -> PAGE FAULT.
//             - If there is a free frame, place it there.
//             - Otherwise remove the oldest page (front of
//               the queue) and insert the new page.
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

    queue<int> frameQueue;          // holds pages in arrival order
    unordered_set<int> inMemory;    // for O(1) "is this page present" check
    int pageFaults = 0;

    cout << "\nStep\tPage\tFrames (front->back = oldest->newest)\tStatus\n";
    for (int i = 0; i < n; i++) {
        int page = pages[i];
        string status;

        if (inMemory.count(page)) {
            status = "HIT";
        } else {
            status = "PAGE FAULT";
            pageFaults++;

            if ((int)frameQueue.size() == frameCount) {
                // memory full -> evict the oldest page
                int oldest = frameQueue.front();
                frameQueue.pop();
                inMemory.erase(oldest);
            }
            frameQueue.push(page);
            inMemory.insert(page);
        }

        // print current frame contents
        cout << i + 1 << "\t" << page << "\t";
        queue<int> tmp = frameQueue;
        while (!tmp.empty()) { cout << tmp.front() << " "; tmp.pop(); }
        cout << "\t\t" << status << "\n";
    }

    cout << "\nTotal Page Faults = " << pageFaults << "\n";
    return 0;
}
