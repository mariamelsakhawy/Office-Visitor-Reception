#include <cstdlib>
#include <cctype>

#define main BST_main
#define readNumber bst_readNumber
#include "BST.cpp"
#undef readNumber
#undef main

#define main checkout_main
#define readNumber checkout_readNumber
#include "checkout.cpp"
#undef readNumber
#undef main

#define main rooms_main
#if defined(__has_include)
#  if __has_include("linked_list.cpp")
#    include "linked_list.cpp"
#  else
#    include "linked list.cpp"
#  endif
#else
#  include "linked_list.cpp"
#endif
#undef main

#define main queue_main
#define readNumber queue_readNumber
#include "queue.cpp"
#undef readNumber
#undef main

struct Stay { int visitorId, roomId; };
struct Entry { int id; string name; };

bool inList(int a[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (a[i] == id) return true;
    return false;
}

// time must be H:MM or HH:MM
bool validTime(const string& t) {
    size_t c = t.find(':');
    if (c == string::npos || c == 0 || c > 2 || t.size() != c + 3) return false;
    for (size_t i = 0; i < t.size(); i++)
        if (i != c && !isdigit((unsigned char)t[i])) return false;
    int h = atoi(t.substr(0, c).c_str()), m = atoi(t.substr(c + 1).c_str());
    return h < 24 && m < 60;
}

// converts a valid HH:MM string to minutes since midnight
int validMinutes(const string& t) {
    size_t c = t.find(':');
    return atoi(t.substr(0, c).c_str()) * 60 + atoi(t.substr(c + 1).c_str());
}

void quitOnEnd() {
    cout << "\nGoodbye!\n";
    exit(0);
}

template <class T>
bool readNum(const char* msg, T& x) {
    cout << msg;
    cin >> x;
    if (cin.fail()) {
        if (cin.eof()) quitOnEnd();
        bad();
        return false;
    }
    int c = cin.peek();
    while (c == ' ' || c == '\t') {
        cin.get();
        c = cin.peek();
    }
    if (c != '\n' && c != EOF) {
        cin.ignore(1000, '\n');
        cout << "invalid input, please enter a number\n";
        return false;
    }
    if (c == '\n') cin.ignore();
    return true;
}

void askText(const char* msg, string& out) {
    string line;
    do {
        cout << msg;
        if (!getline(cin, line)) quitOnEnd();
        out = "";
        bool space = false;
        for (size_t i = 0; i < line.size(); i++) {
            if (isspace((unsigned char)line[i])) space = !out.empty();
            else {
                if (space) out += ' ';
                space = false;
                out += line[i];
            }
        }
        if (out.empty()) cout << "This field cannot be empty.\n";
    } while (out.empty());
}

int findStay(Stay s[], int n, int id, bool byRoom) {
    for (int i = 0; i < n; i++)
        if ((byRoom ? s[i].roomId : s[i].visitorId) == id)
            return i;
    return -1;
}

string lower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

int countNodes(bstNode* node) {
    return node == NULL ? 0 : 1 + countNodes(node->left) + countNodes(node->right);
}

void collect(bstNode* node, Entry arr[], int& k) {
    if (node == NULL) return;
    collect(node->left, arr, k);
    arr[k].id = node->data;
    arr[k].name = node->name;
    k++;
    collect(node->right, arr, k);
}

void insertionSort(Entry arr[], int n) {
    for (int i = 1; i < n; i++) {
        Entry key = arr[i];
        string kn = lower(key.name);
        int j = i - 1;
        while (j >= 0 && (kn < lower(arr[j].name) || (kn == lower(arr[j].name) && key.id < arr[j].id))) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void showSortedByName(bstNode* root) {
    int n = countNodes(root), k = 0;
    if (n == 0) {
        cout << "No visitors registered.\n";
        return;
    }
    Entry* arr = new Entry[n];
    collect(root, arr, k);
    insertionSort(arr, n);
    cout << "Visitors sorted by name:\n";
    for (int i = 0; i < n; i++)
        cout << arr[i].name << " (ID: " << arr[i].id << ")\n";
    delete[] arr;
}

void roomMenu(linkedlist& rooms, Stay s[], int n) {
    int ch, item, cap;
    string name;
    room r;
    listnode* f;

    do {
        cout << "\n    Room Management    \n"
             << "1. Add Room       2. Delete Room    3. Search Room\n"
             << "4. Update Room    5. Display Rooms  6. Room Count\n"
             << "7. Book Room      8. Release Room   9. Find Available\n"
             << "0. Back to Main Menu\n";
        if (!readNum("Enter choice: ", ch)) { ch = -1; continue; }

        switch (ch) {
            case 1:
                if (!readNum("Enter room ID: ", item)) break;
                if (item <= 0) { cout << "Room ID must be positive\n"; break; }
                if (rooms.search(item) != NULL) { cout << "Room ID already exists\n"; break; }
                askText("Enter room name: ", name);
                if (!readNum("Enter room capacity: ", cap)) break;
                if (cap <= 0) { cout << "Capacity must be greater than 0\n"; break; }
                r.id = item;
                r.name = name;
                r.capacity = cap;
                r.isbooked = false;
                rooms.append(r);
                break;
            case 2:
                if (!readNum("Enter room ID to delete: ", item)) break;
                f = rooms.search(item);
                if (f == NULL) cout << "Room not found\n";
                else if (f->data.isbooked) cout << "Cannot delete a booked room\n";
                else rooms.Delete(item);
                break;
            case 3:
                if (!readNum("Enter room ID to search: ", item)) break;
                f = rooms.search(item);
                if (f == NULL) cout << "Room not found\n";
                else cout << "Found: " << f->data.name << " (capacity " << f->data.capacity
                          << (f->data.isbooked ? ", booked)\n" : ", available)\n");
                break;
            case 4:
                if (!readNum("Enter room ID to update: ", item)) break;
                if (rooms.search(item) == NULL) { cout << "Room not found\n"; break; }
                askText("Enter new name: ", name);
                if (!readNum("Enter new capacity: ", cap)) break;
                if (cap > 0) rooms.update(item, name, cap);
                else cout << "Capacity must be greater than 0\n";
                break;
            case 5:
                rooms.display();
                break;
            case 6:
                cout << "Total rooms: " << rooms.count() << endl;
                break;
            case 7:
                if (readNum("Enter room ID to book: ", item)) rooms.bookRoom(item);
                break;
            case 8:
                if (!readNum("Enter room ID to release: ", item)) break;
                if (findStay(s, n, item, true) != -1) cout << "Room is assigned to a visitor, use Checkout instead\n";
                else rooms.releaseRoom(item);
                break;
            case 9:
                f = rooms.findAvailableRoom();
                if (f == NULL) cout << "No available rooms right now\n";
                else cout << "First available room: ID " << f->data.id << " - " << f->data.name
                          << " (capacity " << f->data.capacity << ")\n";
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice\n";
        }
    } while (ch != 0);
}

int main() {
    bstNode* tree = NULL;
    VisitorQueue waiting;
    linkedlist rooms;
    Checkout history;
    Stay stays[100];
    int stayCount = 0, choice, id, roomId, idx;
    bstNode* v;
    string name, lastName, checkoutTime;
    int outIds[MAX_SIZE], outCount = 0;
    string outNames[MAX_SIZE], outTimes[MAX_SIZE];
    bool flag;

    do {
        cout << "\n    Office Visitor Reception System    \n"
             << "1. Register New Visitor\n"
             << "2. Check-in Next Visitor\n"
             << "3. Checkout Visitor\n"
             << "4. Search Visitor by ID\n"
             << "5. Show All Visitors (by ID)\n"
             << "6. Show Waiting Queue\n"
             << "7. Room Management\n"
             << "8. Show Checkout History\n"
             << "9. Delete Visitor\n"
             << "10. Show Visitors Sorted by Name\n"
             << "0. Exit\n";
        if (!readNum("Enter your choice: ", choice)) { choice = -1; continue; }

        switch (choice) {
            case 1:
                if (!readNum("Enter visitor ID: ", id)) break;
                if (id <= 0) { cout << "ID must be positive.\n"; break; }
                if (search(tree, id) != NULL) { cout << "This ID already exists!\n"; break; }
                if (inList(outIds, outCount, id)) { cout << "This ID is already in the checkout history.\n"; break; }
                askText("Enter visitor first name: ", name);
                askText("Enter visitor last name: ", lastName);
                tree = insert(tree, id, name + " " + lastName, flag);
                waiting.enqueue(id);
                break;
            case 2:
                if (waiting.isEmpty()) { cout << "No visitors waiting.\n"; break; }
                if (stayCount >= 100) { cout << "Too many active visitors.\n"; break; }
                waiting.peek(id);
                v = search(tree, id);
                cout << "Next visitor: " << v->name << " (ID: " << id << ")\n";
                if (rooms.findAvailableRoom() == NULL) { cout << "No available rooms right now.\n"; break; }
                rooms.display();
                if (readNum("Enter room ID to assign: ", roomId) && rooms.bookRoom(roomId)) {
                    waiting.dequeue(id);
                    stays[stayCount].visitorId = id;
                    stays[stayCount].roomId = roomId;
                    stayCount++;
                    cout << v->name << " checked in to room " << roomId << ".\n";
                }
                break;
            case 3:
                if (!readNum("Enter visitor ID: ", id)) break;
                v = search(tree, id);
                if (v == NULL) { cout << "Visitor not found.\n"; break; }
                idx = findStay(stays, stayCount, id, false);
                if (idx == -1) { cout << "Visitor is not currently checked in.\n"; break; }
                if (history.isFull()) { cout << "Checkout history is full.\n"; break; }
                askText("Enter checkout time (HH:MM): ", checkoutTime);
                if (!validTime(checkoutTime)) { cout << "Invalid time, use HH:MM (e.g. 14:30).\n"; break; }
                // checkout.cpp stores the time as a double, so we pass minutes since midnight (+1 so it is never 0)
                // the HH:MM text itself is kept in outTimes for display
                if (!history.push(id, v->name, validMinutes(checkoutTime) + 1)) { cout << "Could not record checkout.\n"; break; }
                outIds[outCount] = id;
                outNames[outCount] = v->name;
                outTimes[outCount] = checkoutTime;
                outCount++;
                cout << v->name << " checked out at " << checkoutTime << "\n";
                rooms.releaseRoom(stays[idx].roomId);
                stays[idx] = stays[--stayCount];
                break;
            case 4:
                if (!readNum("Enter visitor ID to search: ", id)) break;
                v = search(tree, id);
                if (v != NULL) cout << "Found: " << v->name << endl;
                else cout << "Not found" << endl;
                break;
            case 5:
                if (tree == NULL) { cout << "No visitors registered.\n"; break; }
                cout << "All Visitors: ";
                inorder(tree);
                cout << endl;
                break;
            case 6:
                waiting.display();
                cout << "Waiting Visitors: " << waiting.size() << "\n";
                break;
            case 7:
                roomMenu(rooms, stays, stayCount);
                break;
            case 8:
                if (outCount == 0) { cout << "Stack is empty.\n"; break; }
                cout << "Recent checkouts (newest first):\n";
                for (int i = outCount - 1; i >= 0; i--)
                    cout << "ID: " << outIds[i] << " | Name: " << outNames[i]
                         << " | Checkout time: " << outTimes[i] << endl;
                break;
            case 9:
                if (!readNum("Enter visitor ID to delete: ", id)) break;
                if (search(tree, id) == NULL) { cout << "Visitor not found.\n"; break; }
                if (waiting.contains(id)) { cout << "Cannot delete a visitor who is waiting in the queue.\n"; break; }
                if (findStay(stays, stayCount, id, false) != -1) { cout << "Cannot delete a visitor who is currently checked in. Use Checkout first.\n"; break; }
                tree = deleteNode(tree, id, flag);
                cout << "Visitor deleted.\n";
                break;
            case 10:
                showSortedByName(tree);
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    destroyTree(tree);
    return 0;
}
