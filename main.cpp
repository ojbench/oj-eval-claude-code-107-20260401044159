#include <iostream>
#include <cstdio>
using namespace std;

namespace LIST
{

    struct NODE {
        int data;
        NODE *next;
    };

    NODE *head = nullptr;
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }

    NODE* move(int i) {
        if (head == nullptr || i < 0) return nullptr;
        NODE *p = head;
        for (int j = 0; j < i; j++) {
            p = p->next;
        }
        return p;
    }

    void insert(int i, int x) {
        NODE *newNode = new NODE;
        newNode->data = x;

        if (len == 0) {
            // Empty list
            head = newNode;
            newNode->next = head;
            len = 1;
        } else if (i == 0) {
            // Insert at head
            NODE *tail = move(len - 1);
            newNode->next = head;
            head = newNode;
            tail->next = head;
            len++;
        } else {
            // Insert at position i
            NODE *prev = move(i - 1);
            newNode->next = prev->next;
            prev->next = newNode;
            len++;
        }
    }

    void remove(int i) {
        if (len == 0) return;

        NODE *toDelete;
        if (len == 1) {
            // Only one node
            toDelete = head;
            head = nullptr;
            len = 0;
        } else if (i == 0) {
            // Remove head
            NODE *tail = move(len - 1);
            toDelete = head;
            head = head->next;
            tail->next = head;
            len--;
        } else {
            // Remove at position i
            NODE *prev = move(i - 1);
            toDelete = prev->next;
            prev->next = toDelete->next;
            len--;
        }
        delete toDelete;
    }

    void remove_insert(int i) {
        if (len <= 1) return;  // No need to move if 0 or 1 element

        // Get the value at position i
        NODE *node = move(i);
        int value = node->data;

        // Remove from position i
        remove(i);

        // Insert at the end (which is position len after removal)
        insert(len, value);
    }

    void get_length() {
        cout << len << endl;
    }

    void query(int i) {
        if (i < 0 || i >= len) {
            cout << -1 << endl;
        } else {
            NODE *node = move(i);
            cout << node->data << endl;
        }
    }

    void get_max() {
        if (len == 0) {
            cout << -1 << endl;
            return;
        }

        NODE *p = head;
        int maxVal = p->data;
        for (int i = 1; i < len; i++) {
            p = p->next;
            if (p->data > maxVal) {
                maxVal = p->data;
            }
        }
        cout << maxVal << endl;
    }

    void clear() {
        if (head == nullptr) return;

        NODE *p = head;
        NODE *next;
        for (int i = 0; i < len; i++) {
            next = p->next;
            delete p;
            p = next;
        }
        head = nullptr;
        len = 0;
    }

}

int n;
int main()
{
    cin >> n;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_)
    {
        cin >> op;
        switch(op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p,x);
                break;
            case 2:
                cin >> p;
                LIST::query(p);
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                cin >> p;
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
