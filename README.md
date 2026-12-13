# Browser History Simulator

Data Structures course project, group G3 . Ahmed Wael 25030427 / Eman Ahmed 25030164 / Shahd Hassan 25030468 / Abanoub Zareef 25030342
 Teaching assistant: Dr/ Shaimaa Ayman.

## Team

Group G3. The team names and university numbers are in the copy of this README that goes to
the teaching assistant, not in the public repository.

## What the program does

The program is a single-window browser history simulator. It keeps several tabs open at
the same time, lets you move Back and Forward inside each tab, closes and reopens tabs,
records every page you visit, and stores bookmarks. Everything the window shows is kept
in data structures written by hand, in `DataStructures.h` and `BrowserEngine.h`. No STL
container holds the tab list, the history, the closed tabs or the bookmarks.

The window has five panels: the tab strip with the navigation buttons, the active page
view with the Back and Forward stacks drawn as cards, the history grid with its search box
and CSV export, the bookmark tree drawn as an in-order row of chips, and a status bar that
prints how many nodes are allocated, the last action, and the cost of that action.

## How to build and run

Requirements: Windows 10 or 11, Visual Studio 2022 with the **Desktop development with
C++** workload and the **C++/CLI support for v143 build tools** component (it is an
optional component in the installer), and the .NET Framework 4.7.2 targeting pack.

1. Open `Browser History Simulator.vcxproj` in Visual Studio 2022.
2. Choose configuration `Debug` and platform `x64`.
3. Build with **Ctrl+Shift+B**, then run with **F5**.

From a command line instead:

```
msbuild "Browser History Simulator.vcxproj" /p:Configuration=Debug /p:Platform=x64
x64\Debug\BrowserHistorySimulator.exe
```

The project is C++/CLI (`/clr`) with Windows Forms, targeting .NET Framework 4.7.2, so it
builds and runs on Windows only.

## Files in this folder

| File | What it is |
|------|------------|
| `DataStructures.h` | The four structures: `PageStack`, `HistoryLog`, `ClosedTabStack`, `BookmarkBST`, plus the `Page`, `HistoryEntry`, `BookmarkNode` and `Tab` records |
| `BrowserEngine.h` | All operations on those structures: new tab, navigate, back, forward, close, reopen, switch, bookmark, search, export |
| `MainForm.h` | The window: owner-drawn stacks, the grid, the chip row, and every event handler |
| `MainForm.cpp` | Program entry point |
| `BrowsingHistory_Export.csv` | A history file exported by the program, four quoted fields per row: title, URL, tab, timestamp |
| `Browser History Simulator.vcxproj`, `.filters` | Visual Studio project files |
| `BrowserHistorySimulator_Project_Report.pdf` | The project report: problem, design, structures, algorithms, complexity, test cases, screenshots, limitations |
| `BrowserHistorySimulator_Presentation.pdf`, `.pptx` | The presentation slides |
| `GitHub_Repository_Link.txt` | Link to the public repository for this project |

## Data structures used

| Structure | Type | Used for | Main operations |
|-----------|------|----------|-----------------|
| `PageStack` | singly linked list, LIFO | Back and Forward in one tab | `push` O(1), `pop` O(1), `peek` O(1) |
| `HistoryLog` | doubly linked list with head and tail | Every visit in the whole session | `append` O(1) at the tail, search O(n), export O(n) |
| `ClosedTabStack` | stack of tab pointers | Reopen button | `push` O(1), `pop` O(1) |
| `BookmarkBST` | binary search tree keyed by page title | Bookmarks | insert O(log n) on a typical shape, delete O(log n), in-order read O(m) |
| Tab list | singly linked list with a tail pointer | The open tabs | add O(1) at the tail, remove O(1) once the node is known, switch O(n) |

The history grid is filled by an in-order walk of the tree, so the bookmark chips come out
alphabetical without a sort step.
