#pragma once
#include <string>
#include <vector>
#include <ctime>
#include <cctype>
#include <fstream>
#include <utility>

struct Page {
    std::string url;
    std::string title;
    std::string timeStr;
    std::string tabName;

    Page(std::string u = "", std::string t = "", std::string tab = "Tab 1") {
        url = u;
        title = t;
        tabName = tab;
        time_t now = time(0);
        tm ltm{};
        localtime_s(&ltm, &now);
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &ltm);
        timeStr = buf;
    }
};

// 1. Custom Stack (Singly Linked List) for O(1) Back/Forward Navigation
class PageStack {
private:
    struct Node {
        Page info;
        Node* next;
        Node(Page p) : info(p), next(nullptr) {}
    };
    Node* top;
    int count;

public:
    PageStack() : top(nullptr), count(0) {}
    ~PageStack() { clear(); }

    bool isEmpty() const { return top == nullptr; }
    int getSize() const { return count; }

    void push(Page p) {
        Node* newNode = new Node(p);
        newNode->next = top;
        top = newNode;
        count++;
    }

    Page pop() {
        if (isEmpty()) return Page();
        Node* temp = top;
        Page val = temp->info;
        top = top->next;
        delete temp;
        count--;
        return val;
    }

    void clear() {
        while (!isEmpty()) pop();
    }

    std::vector<Page> toVector() const {
        std::vector<Page> list;
        Node* curr = top;
        while (curr != nullptr) {
            list.push_back(curr->info);
            curr = curr->next;
        }
        return list;
    }
};

// 2. Doubly Linked List for Chronological History Log & CSV Export
class HistoryLog {
private:
    struct DNode {
        Page info;
        DNode* next;
        DNode* prev;
        DNode(Page p) : info(p), next(nullptr), prev(nullptr) {}
    };
    DNode* head;
    DNode* tail;
    int count;

    static std::string toLower(std::string text) {
        for (size_t i = 0; i < text.length(); i++) {
            text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
        }
        return text;
    }

public:
    HistoryLog() : head(nullptr), tail(nullptr), count(0) {}
    ~HistoryLog() { clearAll(); }

    int getSize() const { return count; }

    void insert(Page p) {
        DNode* newNode = new DNode(p);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    std::vector<Page> search(std::string key) const {
        std::vector<Page> res;
        std::string k = toLower(key);
        DNode* curr = tail;
        while (curr != nullptr) {
            if (k.empty() ||
                toLower(curr->info.title).find(k) != std::string::npos ||
                toLower(curr->info.url).find(k) != std::string::npos ||
                toLower(curr->info.tabName).find(k) != std::string::npos) {
                res.push_back(curr->info);
            }
            curr = curr->prev;
        }
        return res;
    }

    bool exportToCSV(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) return false;
        file << "Title,URL,Tab,Timestamp\n";
        DNode* curr = tail;
        while (curr != nullptr) {
            file << "\"" << curr->info.title << "\","
                << "\"" << curr->info.url << "\","
                << "\"" << curr->info.tabName << "\","
                << "\"" << curr->info.timeStr << "\"\n";
            curr = curr->prev;
        }
        file.close();
        return true;
    }

    void clearAll() {
        DNode* curr = head;
        while (curr != nullptr) {
            DNode* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
        head = tail = nullptr;
        count = 0;
    }
};

// 3. Binary Search Tree (BST) for O(log n) Alphabetical Bookmarks
class BookmarkBST {
private:
    struct BSTNode {
        std::string title;
        std::string url;
        BSTNode* left;
        BSTNode* right;
        BSTNode(std::string t, std::string u) : title(t), url(u), left(nullptr), right(nullptr) {}
    };
    BSTNode* root;
    int count;

    BSTNode* insertRec(BSTNode* node, std::string t, std::string u, bool& added) {
        if (node == nullptr) {
            added = true;
            return new BSTNode(t, u);
        }
        if (t < node->title) {
            node->left = insertRec(node->left, t, u, added);
        }
        else if (t > node->title) {
            node->right = insertRec(node->right, t, u, added);
        }
        else {
            node->url = u;
        }
        return node;
    }

    BSTNode* findMin(BSTNode* node) {
        while (node && node->left != nullptr) node = node->left;
        return node;
    }

    BSTNode* removeRec(BSTNode* node, std::string t, bool& removed) {
        if (node == nullptr) return nullptr;
        if (t < node->title) {
            node->left = removeRec(node->left, t, removed);
        }
        else if (t > node->title) {
            node->right = removeRec(node->right, t, removed);
        }
        else {
            removed = true;
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* temp = findMin(node->right);
            node->title = temp->title;
            node->url = temp->url;
            bool dummy = false;
            node->right = removeRec(node->right, temp->title, dummy);
        }
        return node;
    }

    bool containsRec(BSTNode* node, const std::string& url) const {
        if (!node) return false;
        if (node->url == url) return true;
        return containsRec(node->left, url) || containsRec(node->right, url);
    }

    void inOrderRec(BSTNode* node, std::vector<std::pair<std::string, std::string>>& list) const {
        if (!node) return;
        inOrderRec(node->left, list);
        list.push_back({ node->title, node->url });
        inOrderRec(node->right, list);
    }

    void destroyRec(BSTNode* node) {
        if (!node) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    BookmarkBST() : root(nullptr), count(0) {}
    ~BookmarkBST() { destroyRec(root); }

    int getSize() const { return count; }

    void addBookmark(std::string title, std::string url) {
        bool added = false;
        root = insertRec(root, title, url, added);
        if (added) count++;
    }

    void removeBookmarkByTitle(std::string title) {
        bool removed = false;
        root = removeRec(root, title, removed);
        if (removed) count--;
    }

    bool isUrlBookmarked(const std::string& url) const {
        return containsRec(root, url);
    }

    std::vector<std::pair<std::string, std::string>> getSortedBookmarks() const {
        std::vector<std::pair<std::string, std::string>> list;
        inOrderRec(root, list);
        return list;
    }
};