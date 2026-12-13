#pragma once
#include "DataStructures.h"

// Doubly Linked List Node representing an Independent Browser Tab
struct BrowserTab {
    int id;
    std::string name;
    PageStack backStack;
    PageStack forwardStack;
    Page current;
    bool hasPage;
    BrowserTab* prev;
    BrowserTab* next;

    BrowserTab(int tabId, std::string tabName) {
        id = tabId;
        name = tabName;
        hasPage = false;
        prev = nullptr;
        next = nullptr;
    }

    int getNodeCount() const {
        return backStack.getSize() + forwardStack.getSize() + (hasPage ? 1 : 0);
    }
};

// Stack of Closed Tabs to support "Reopen Closed Tab"
class ClosedTabStack {
private:
    struct TabNode {
        BrowserTab* tabData;
        TabNode* next;
        TabNode(BrowserTab* t) : tabData(t), next(nullptr) {}
    };
    TabNode* top;
    int count;

public:
    ClosedTabStack() : top(nullptr), count(0) {}

    ~ClosedTabStack() {
        while (!isEmpty()) {
            BrowserTab* t = pop();
            delete t;
        }
    }

    bool isEmpty() const { return top == nullptr; }
    int getSize() const { return count; }

    void push(BrowserTab* t) {
        t->prev = nullptr;
        t->next = nullptr;
        TabNode* node = new TabNode(t);
        node->next = top;
        top = node;
        count++;
    }

    BrowserTab* pop() {
        if (isEmpty()) return nullptr;
        TabNode* temp = top;
        BrowserTab* t = temp->tabData;
        top = top->next;
        delete temp;
        count--;
        return t;
    }

    int getTotalStoredNodes() const {
        int total = count;
        TabNode* curr = top;
        while (curr) {
            total += curr->tabData->getNodeCount();
            curr = curr->next;
        }
        return total;
    }
};

// Master Controller Integrating All Data Structures
class AuraBrowserEngine {
public:
    BrowserTab* tabHead;
    BrowserTab* tabTail;
    BrowserTab* activeTab;
    int tabCount;
    int nextTabId;

    ClosedTabStack closedTabs;
    HistoryLog history;
    BookmarkBST bookmarks;

    std::string lastOperation;
    std::string lastComplexity;

    AuraBrowserEngine() {
        tabHead = tabTail = activeTab = nullptr;
        tabCount = 0;
        nextTabId = 1;

        bookmarks.addBookmark("Google", "https://www.google.com");
        bookmarks.addBookmark("GitHub", "https://github.com");
        bookmarks.addBookmark("YouTube", "https://www.youtube.com");
        bookmarks.addBookmark("StackOverflow", "https://stackoverflow.com");

        createNewTab("https://www.google.com", "Google");
        lastOperation = "Initialized AuraBrowser Engine";
        lastComplexity = "O(1)";
    }

    ~AuraBrowserEngine() {
        BrowserTab* curr = tabHead;
        while (curr) {
            BrowserTab* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

    void createNewTab(std::string url = "https://www.google.com", std::string title = "Google") {
        std::string tName = "Tab " + std::to_string(nextTabId);
        BrowserTab* newTab = new BrowserTab(nextTabId++, tName);
        if (!tabHead) {
            tabHead = tabTail = newTab;
        }
        else {
            tabTail->next = newTab;
            newTab->prev = tabTail;
            tabTail = newTab;
        }
        tabCount++;
        activeTab = newTab;
        openPageInActiveTab(url, title);
        lastOperation = "Created " + tName + " (Doubly Linked List Tail Insert)";
        lastComplexity = "O(1)";
    }

    void switchTab(int tabId) {
        BrowserTab* curr = tabHead;
        while (curr) {
            if (curr->id == tabId) {
                activeTab = curr;
                lastOperation = "Switched to " + curr->name;
                lastComplexity = "O(n)";
                return;
            }
            curr = curr->next;
        }
    }

    bool closeActiveTab() {
        if (!activeTab || tabCount <= 1) return false;
        BrowserTab* toClose = activeTab;

        if (toClose->prev) toClose->prev->next = toClose->next;
        else tabHead = toClose->next;

        if (toClose->next) toClose->next->prev = toClose->prev;
        else tabTail = toClose->prev;

        activeTab = toClose->next ? toClose->next : toClose->prev;
        tabCount--;

        closedTabs.push(toClose);
        lastOperation = "Closed " + toClose->name + " -> Pushed to ClosedTabStack";
        lastComplexity = "O(1)";
        return true;
    }

    bool reopenClosedTab() {
        if (closedTabs.isEmpty()) return false;
        BrowserTab* restored = closedTabs.pop();
        if (!tabHead) {
            tabHead = tabTail = restored;
        }
        else {
            tabTail->next = restored;
            restored->prev = tabTail;
            tabTail = restored;
        }
        tabCount++;
        activeTab = restored;
        lastOperation = "Restored " + restored->name + " from ClosedTabStack";
        lastComplexity = "O(1)";
        return true;
    }

    void openPageInActiveTab(std::string url, std::string title) {
        if (!activeTab) return;
        if (activeTab->hasPage) {
            activeTab->backStack.push(activeTab->current);
        }
        activeTab->current = Page(url, title, activeTab->name);
        activeTab->hasPage = true;
        activeTab->forwardStack.clear();
        history.insert(activeTab->current);

        lastOperation = "Navigated to '" + title + "' (Push BackStack + Append DLL)";
        lastComplexity = "O(1)";
    }

    bool goBack() {
        if (!activeTab || activeTab->backStack.isEmpty()) return false;
        activeTab->forwardStack.push(activeTab->current);
        activeTab->current = activeTab->backStack.pop();
        activeTab->current.tabName = activeTab->name;
        history.insert(activeTab->current);

        lastOperation = "Back Navigation (Pop BackStack -> Push ForwardStack)";
        lastComplexity = "O(1)";
        return true;
    }

    bool goForward() {
        if (!activeTab || activeTab->forwardStack.isEmpty()) return false;
        activeTab->backStack.push(activeTab->current);
        activeTab->current = activeTab->forwardStack.pop();
        activeTab->current.tabName = activeTab->name;
        history.insert(activeTab->current);

        lastOperation = "Forward Navigation (Pop ForwardStack -> Push BackStack)";
        lastComplexity = "O(1)";
        return true;
    }

    void toggleBookmarkCurrent() {
        if (!activeTab || !activeTab->hasPage) return;
        if (bookmarks.isUrlBookmarked(activeTab->current.url)) {
            bookmarks.removeBookmarkByTitle(activeTab->current.title);
            lastOperation = "Removed Bookmark '" + activeTab->current.title + "' from BST";
            lastComplexity = "O(log n)";
        }
        else {
            bookmarks.addBookmark(activeTab->current.title, activeTab->current.url);
            lastOperation = "Inserted Bookmark '" + activeTab->current.title + "' into BST";
            lastComplexity = "O(log n)";
        }
    }

    int getTotalHeapNodes() const {
        int total = history.getSize() + bookmarks.getSize() + closedTabs.getTotalStoredNodes();
        BrowserTab* curr = tabHead;
        while (curr) {
            total += 1 + curr->getNodeCount();
            curr = curr->next;
        }
        return total;
    }
};