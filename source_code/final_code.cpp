#include <iostream>
#include <sstream>
#include <string>
using namespace std;



int readNumber() {
    string line;
    int num;
    while (true) {
        if (!getline(cin, line))
            return 0;
        stringstream ss(line);
        if (ss >> num) {
            ss >> ws;
            if (ss.eof())
                return num;
        }
        cout << "Please enter a valid number: ";
    }
}

double readDouble() {
    string line;
    double num;
    while (true) {
        if (!getline(cin, line))
            return 0;
        stringstream ss(line);
        if (ss >> num) {
            ss >> ws;
            if (ss.eof())
                return num;
        }
        cout << "Please enter a valid number: ";
    }
}

string readName() {
    string name;
    while (true) {
        if (!getline(cin, name))
            return "";
        if (name.find_first_not_of(" \t") != string::npos)
            return name;
        cout << "Name cannot be empty. Enter name: ";
    }
}

string readText(const string& label) {
    string text;
    while (true) {
        cout << label;
        if (!getline(cin, text))
            return "";
        if (text.find_first_not_of(" \t") != string::npos)
            return text;
        cout << "This field cannot be empty.\n";
    }
}



struct bstNode {
    int data;
    string name;
    bstNode* left;
    bstNode* right;

    bstNode(int id, string n) : data(id), name(n), left(NULL), right(NULL) {}
};

bstNode* insert(bstNode* root, int id, const string& name, bool& added) {
    if (root == NULL) {
        added = true;
        return new bstNode(id, name);
    }
    if (id < root->data)
        root->left = insert(root->left, id, name, added);
    else if (id > root->data)
        root->right = insert(root->right, id, name, added);
    else
        added = false;
    return root;
}

bstNode* search(bstNode* root, int id) {
    if (root == NULL || root->data == id)
        return root;
    if (id > root->data)
        return search(root->right, id);
    return search(root->left, id);
}

bstNode* findMin(bstNode* node) {
    while (node->left != NULL)
        node = node->left;
    return node;
}

bstNode* deleteNode(bstNode* root, int id, bool& deleted) {
    if (root == NULL) {
        deleted = false;
        return NULL;
    }
    if (id < root->data) {
        root->left = deleteNode(root->left, id, deleted);
    } else if (id > root->data) {
        root->right = deleteNode(root->right, id, deleted);
    } else {
        deleted = true;
        if (root->left == NULL) {
            bstNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            bstNode* temp = root->left;
            delete root;
            return temp;
        }
        bstNode* successor = findMin(root->right);
        root->data = successor->data;
        root->name = successor->name;
        bool dummy;
        root->right = deleteNode(root->right, successor->data, dummy);
    }
    return root;
}

void inorder(bstNode* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    cout << node->data << " (" << node->name << ")  ";
    inorder(node->right);
}

void preorder(bstNode* node) {
    if (node == NULL)
        return;
    cout << node->data << " (" << node->name << ")  ";
    preorder(node->left);
    preorder(node->right);
}

void destroyTree(bstNode* node) {
    if (node == NULL)
        return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}



struct CHECKOUTTIME {
    int visitorID;
    string name;
    double checkoutTime;
};

const int MAX_SIZE = 100;

class Checkout {
private:
    CHECKOUTTIME checkout[MAX_SIZE];
    int top = -1;

public:
    bool isFull() {
        return top == MAX_SIZE - 1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool exists(int id) {
        for (int i = 0; i <= top; i++) {
            if (checkout[i].visitorID == id)
                return true;
        }
        return false;
    }

    bool push(int visitorID, string name, double checkoutTime) {
        if (isFull() || checkoutTime <= 0)
            return false;
        top++;
        checkout[top].visitorID = visitorID;
        checkout[top].name = name;
        checkout[top].checkoutTime = checkoutTime;
        return true;
    }

    bool pop(CHECKOUTTIME& removed) {
        if (isEmpty())
            return false;
        removed = checkout[top];
        top--;
        return true;
    }

    void peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "ID: " << checkout[top].visitorID << endl;
        cout << "Name: " << checkout[top].name << endl;
        cout << "Checkout time: " << checkout[top].checkoutTime << endl;
    }

    int size() {
        return top + 1;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Recent checkouts (newest first):\n";
        for (int i = top; i >= 0; i--) {
            cout << "ID: " << checkout[i].visitorID
                 << " | Name: " << checkout[i].name
                 << " | Checkout time: " << checkout[i].checkoutTime << endl;
        }
    }

    
    
    void displaySortedByTime() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        int n = size();
        CHECKOUTTIME temp[MAX_SIZE];
        for (int i = 0; i < n; i++)
            temp[i] = checkout[i];

        for (int i = 1; i < n; i++) {
            CHECKOUTTIME key = temp[i];
            int j = i - 1;
            while (j >= 0 && temp[j].checkoutTime > key.checkoutTime) {
                temp[j + 1] = temp[j];
                j--;
            }
            temp[j + 1] = key;
        }

        cout << "Checkouts sorted by time (earliest first):\n";
        for (int i = 0; i < n; i++) {
            cout << "ID: " << temp[i].visitorID
                 << " | Name: " << temp[i].name
                 << " | Checkout time: " << temp[i].checkoutTime << endl;
        }
    }
};



class room {
public:
    int id;
    string name;
    int capacity;
    bool isbooked;
    int visitorID; 
};

class listnode {
public:
    room data;
    listnode* next;
};

class linkedlist {
private:
    listnode* head;
    int size;

public:
    linkedlist() {
        head = NULL;
        size = 0;
    }

    ~linkedlist() {
        clear();
    }

    bool isempty() {
        return (head == NULL);
    }

    int count() {
        return size;
    }

    listnode* search(int item) {
        listnode* temp = head;
        while (temp != NULL) {
            if (temp->data.id == item) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    bool isfound(int item) {
        return (search(item) != NULL);
    }

    void append(room r) {
        if (isfound(r.id)) {
            cout << "room id already exists\n";
            return;
        }
        listnode* newnode = new listnode;
        newnode->data = r;
        newnode->next = NULL;
        if (isempty()) {
            head = newnode;
        } else {
            listnode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newnode;
        }
        size++;
    }

    void Delete(int item) {
        if (isempty()) {
            cout << "the list is empty\n";
            return;
        }
        listnode* delptr = head;
        listnode* prev = NULL;
        while (delptr != NULL && delptr->data.id != item) {
            prev = delptr;
            delptr = delptr->next;
        }
        if (delptr == NULL) {
            cout << "item not found\n";
            return;
        }
        if (delptr->data.isbooked) {
            cout << "cannot delete a booked room\n";
            return;
        }
        if (prev == NULL) {
            head = delptr->next;
        } else {
            prev->next = delptr->next;
        }
        delete delptr;
        size--;
    }

    void update(int item, string newname, int newcapacity) {
        listnode* temp = search(item);
        if (temp == NULL) {
            cout << "item not found\n";
            return;
        }
        temp->data.name = newname;
        temp->data.capacity = newcapacity;
    }

    bool bookRoom(int item, int visitorID = 0) {
        listnode* temp = search(item);
        if (temp == NULL) {
            cout << "room not found\n";
            return false;
        }
        if (temp->data.isbooked) {
            cout << "room is already booked\n";
            return false;
        }
        temp->data.isbooked = true;
        temp->data.visitorID = visitorID;
        cout << "room " << temp->data.name << " booked successfully\n";
        return true;
    }

    bool releaseRoom(int item) {
        listnode* temp = search(item);
        if (temp == NULL) {
            cout << "room not found\n";
            return false;
        }
        if (!temp->data.isbooked) {
            cout << "room is already available\n";
            return false;
        }
        temp->data.isbooked = false;
        temp->data.visitorID = 0;
        cout << "room " << temp->data.name << " is now available\n";
        return true;
    }

    listnode* findAvailableRoom() {
        listnode* temp = head;
        while (temp != NULL) {
            if (!temp->data.isbooked) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    listnode* findRoomByVisitor(int visitorID) {
        listnode* temp = head;
        while (temp != NULL) {
            if (temp->data.isbooked && temp->data.visitorID == visitorID) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    void display() {
        if (isempty()) {
            cout << "the list is empty\n";
            return;
        }
        listnode* temp = head;
        cout << "id\tname\t\tcapacity\tstatus\n";
        while (temp != NULL) {
            cout << temp->data.id << "\t" << temp->data.name << "\t\t" << temp->data.capacity << "\t\t";
            if (temp->data.isbooked) {
                cout << "booked\n";
            } else {
                cout << "available\n";
            }
            temp = temp->next;
        }
    }

    void clear() {
        while (head != NULL) {
            listnode* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }
};

bool bad() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "invalid input, please enter a number\n";
        return true;
    }
    return false;
}

bool readroom(room& r) {
    cout << "enter room id: ";
    r.id = readNumber();
    if (r.id <= 0) {
        cout << "room id must be positive\n";
        return false;
    }
    r.name = readText("enter room name: ");
    cout << "enter room capacity: ";
    r.capacity = readNumber();
    if (r.capacity <= 0) {
        cout << "capacity must be greater than 0\n";
        return false;
    }
    r.isbooked = false;
    r.visitorID = 0;
    return true;
}



struct QueueNode {
    int visitorID;
    QueueNode* next;

    QueueNode(int id) : visitorID(id), next(NULL) {}
};

class VisitorQueue {
private:
    QueueNode *front, *rear;
    int count;

public:
    VisitorQueue() {
        front = rear = NULL;
        count = 0;
    }

    ~VisitorQueue() {
        while (front != NULL) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = NULL;
        count = 0;
    }

    bool contains(int id) {
        QueueNode* curr = front;
        while (curr != NULL) {
            if (curr->visitorID == id)
                return true;
            curr = curr->next;
        }
        return false;
    }

    void enqueue(int id) {
        QueueNode* n = new QueueNode(id);
        if (rear == NULL) {
            front = rear = n;
        } else {
            rear->next = n;
            rear = n;
        }
        count++;
        cout << "Visitor added successfully.\n";
    }

    bool dequeue(int& id) {
        if (front == NULL) {
            cout << "Queue is empty.\n";
            return false;
        }
        QueueNode* temp = front;
        id = front->visitorID;
        front = front->next;
        delete temp;
        count--;
        if (front == NULL)
            rear = NULL;
        return true;
    }

    bool peek(int& id) {
        if (front == NULL)
            return false;
        id = front->visitorID;
        return true;
    }

    bool isEmpty() {
        return front == NULL;
    }

    int size() {
        return count;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        QueueNode* curr = front;
        cout << "\nWaiting Visitors:\n";
        while (curr != NULL) {
            cout << curr->visitorID << "\n";
            curr = curr->next;
        }
    }
};



void bstMenu(bstNode*& root, linkedlist& rooms) {
    int choice;
    do {
        cout << "\n--- Visitor BST Menu ---\n"
             << "1. Add visitor\n"
             << "2. Search visitor by ID\n"
             << "3. Delete visitor\n"
             << "4. Show all visitors (Inorder)\n"
             << "5. Show tree (Preorder)\n"
             << "0. Back to Main Menu\n"
             << "Choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: {
            cout << "Enter visitor ID: ";
            int id = readNumber();
            if (id <= 0) {
                cout << "ID must be positive.\n";
                break;
            }
            cout << "Enter visitor name: ";
            string name = readName();
            bool added;
            root = insert(root, id, name, added);
            if (added)
                cout << "Visitor added successfully.\n";
            else
                cout << "This ID already exists!\n";
            break;
        }
        case 2: {
            if (root == NULL) {
                cout << "The tree is empty.\n";
                break;
            }
            cout << "Enter visitor ID to search: ";
            int id = readNumber();
            bstNode* result = search(root, id);
            if (result != NULL)
                cout << "Found: " << result->name << "\n";
            else
                cout << "Not found\n";
            break;
        }
        case 3: {
            if (root == NULL) {
                cout << "The tree is empty.\n";
                break;
            }
            cout << "Enter visitor ID to delete: ";
            int id = readNumber();
            if (rooms.findRoomByVisitor(id) != NULL) {
                cout << "Cannot delete a visitor who is currently checked in.\n";
                break;
            }
            bool deleted;
            root = deleteNode(root, id, deleted);
            if (deleted)
                cout << "Visitor deleted.\n";
            else
                cout << "Visitor not found.\n";
            break;
        }
        case 4:
            if (root == NULL) {
                cout << "The tree is empty.\n";
            } else {
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << "\n";
            }
            break;
        case 5:
            if (root == NULL) {
                cout << "The tree is empty.\n";
            } else {
                cout << "Preorder Traversal: ";
                preorder(root);
                cout << "\n";
            }
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 0);
}

void checkoutMenu(Checkout& c, linkedlist& rooms) {
    int choice;
    do {
        cout << "\n--- Stack Menu ---\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Peek\n";
        cout << "4. Check if stack is empty\n";
        cout << "5. Check if stack is full\n";
        cout << "6. Size of the stack\n";
        cout << "7. Display\n";
        cout << "8. Display sorted by checkout time (Insertion Sort)\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: {
            cout << "Enter visitor ID: ";
            int id = readNumber();
            if (id <= 0) {
                cout << "ID must be positive.\n";
                break;
            }
            listnode* visitorRoom = rooms.findRoomByVisitor(id);
            if (visitorRoom == NULL) {
                cout << "This visitor is not currently checked in.\n";
                break;
            }
            string name = readText("Enter visitor name: ");
            cout << "Enter checkout time: ";
            double time = readDouble();
            if (time <= 0) {
                cout << "Checkout time must be greater than 0.\n";
                break;
            }
            if (c.push(id, name, time)) {
                rooms.releaseRoom(visitorRoom->data.id);
                cout << "Checkout recorded.\n";
            } else
                cout << "Stack is full. Cannot add more records.\n";
            break;
        }
        case 2: {
            CHECKOUTTIME removed;
            if (c.pop(removed))
                cout << "Removed: " << removed.name << " (ID " << removed.visitorID
                     << ", " << removed.checkoutTime << ")\n";
            else
                cout << "Stack is empty. Nothing to remove.\n";
            break;
        }
        case 3:
            c.peek();
            break;
        case 4:
            if (c.isEmpty())
                cout << "Stack is empty.\n";
            else
                cout << "Stack is not empty.\n";
            break;
        case 5:
            if (c.isFull())
                cout << "Stack is full.\n";
            else
                cout << "Stack is not full.\n";
            break;
        case 6:
            cout << "Current size of stack: " << c.size() << "\n";
            break;
        case 7:
            c.display();
            break;
        case 8:
            c.displaySortedByTime();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 0);
}

void roomsMenu(linkedlist& l1) {
    int choice;
    int item;
    int newcapacity;
    int visitorId;
    string newname;
    room r;

    do {
        cout << "\n--- Rooms Linked List Menu ---\n";
        cout << "1) add room   2) delete\n";
        cout << "3) search     4) update        5) display        6) count\n";
        cout << "7) book room  8) release room  9) find available 0) back to main menu\n";
        cout << "enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            if (readroom(r)) {
                l1.append(r);
            }
            break;
        case 2:
            cout << "enter room id to delete: ";
            item = readNumber();
            l1.Delete(item);
            break;
        case 3: {
            cout << "enter room id to search: ";
            item = readNumber();
            listnode* found = l1.search(item);
            if (found != NULL) {
                cout << "item is found: " << found->data.name
                     << " (capacity " << found->data.capacity << ", ";
                if (found->data.isbooked)
                    cout << "booked)\n";
                else
                    cout << "available)\n";
            } else {
                cout << "item not found\n";
            }
            break;
        }
        case 4:
            cout << "enter room id to update: ";
            item = readNumber();
            if (!l1.isfound(item)) {
                cout << "item not found\n";
                break;
            }
            newname = readText("enter the new name: ");
            cout << "enter the new capacity: ";
            newcapacity = readNumber();
            if (newcapacity <= 0) {
                cout << "capacity must be greater than 0\n";
                break;
            }
            l1.update(item, newname, newcapacity);
            break;
        case 5:
            l1.display();
            break;
        case 6:
            cout << "the list contains: " << l1.count() << endl;
            break;
        case 7:
            cout << "enter room id to book: ";
            item = readNumber();
            cout << "enter visitor id: ";
            visitorId = readNumber();
            if (visitorId <= 0) {
                cout << "visitor id must be positive\n";
                break;
            }
            if (l1.findRoomByVisitor(visitorId) != NULL) {
                cout << "this visitor already has a room\n";
                break;
            }
            l1.bookRoom(item, visitorId);
            break;
        case 8:
            cout << "enter room id to release: ";
            item = readNumber();
            l1.releaseRoom(item);
            break;
        case 9: {
            listnode* avail = l1.findAvailableRoom();
            if (avail != NULL) {
                cout << "first available room: ID " << avail->data.id
                     << " - " << avail->data.name
                     << " (capacity " << avail->data.capacity << ")\n";
            } else {
                cout << "no available rooms right now\n";
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "invalid choice\n";
        }
    } while (choice != 0);
}

void queueMenu(VisitorQueue& q, linkedlist& rooms) {
    int choice, id;
    do {
        cout << "\n--- Office Visitor Reception (Queue) ---\n"
             << "1. Add Visitor\n"
             << "2. Call Next Visitor\n"
             << "3. Show Next Visitor\n"
             << "4. Display Waiting Visitors\n"
             << "5. Show Number of Visitors\n"
             << "6. Check if Queue is Empty\n"
             << "0. Back to Main Menu\n"
             << "Enter choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter Visitor ID: ";
            id = readNumber();
            if (id <= 0) {
                cout << "ID must be positive.\n";
            } else if (q.contains(id)) {
                cout << "This ID already exists.\n";
            } else if (rooms.findRoomByVisitor(id) != NULL) {
                cout << "This visitor is already checked in.\n";
            } else {
                q.enqueue(id);
            }
            break;
        case 2:
            if (q.peek(id)) {
                cout << "Visitor " << id << " is next. Use option 5 in the Main Menu to check them in.\n";
            } else {
                cout << "Queue is empty.\n";
            }
            break;
        case 3:
            if (q.peek(id))
                cout << "Next Visitor ID: " << id << "\n";
            else
                cout << "Queue is empty.\n";
            break;
        case 4:
            q.display();
            break;
        case 5:
            cout << "Waiting Visitors: " << q.size() << "\n";
            break;
        case 6:
            cout << (q.isEmpty() ? "Queue is empty.\n" : "Queue is not empty.\n");
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}



int main() {
    bstNode* visitorTree = NULL;
    VisitorQueue waitingQueue;
    linkedlist roomsList;
    Checkout checkoutStack;

    int mainChoice;

    do {
        cout << "\n=============================================\n"
             << "   Office Visitor & Room Management System\n"
             << "=============================================\n"
             << "1. Waiting Queue Menu (Queue)\n"
             << "2. Visitors Directory Menu (BST)\n"
             << "3. Rooms Management Menu (Linked List)\n"
             << "4. Checkout Records Menu (Stack)\n"
             << "---------------------------------------------\n"
             << "5. Full Visitor Check-In  (Queue -> BST + Room)\n"
             << "6. Full Visitor Check-Out (Room -> Stack)\n"
             << "0. Exit\n"
             << "Enter choice: ";

        mainChoice = readNumber();

        switch (mainChoice) {
        case 1:
            queueMenu(waitingQueue, roomsList);
            break;

        case 2:
            bstMenu(visitorTree, roomsList);
            break;

        case 3:
            roomsMenu(roomsList);
            break;

        case 4:
            checkoutMenu(checkoutStack, roomsList);
            break;

        case 5: {
            
            int id;
            if (!waitingQueue.peek(id)) {
                cout << "Queue is empty.\n";
                break;
            }

            listnode* avail = roomsList.findAvailableRoom();
            if (avail == NULL) {
                cout << "No available rooms right now. Visitor stays in the queue.\n";
                break;
            }
            waitingQueue.dequeue(id);

            cout << "Processing Visitor ID: " << id << "\n";
            bstNode* visitor = search(visitorTree, id);
            if (visitor == NULL) {
                cout << "New visitor! Enter visitor name: ";
                string name = readName();
                bool added;
                visitorTree = insert(visitorTree, id, name, added);
            } else {
                cout << "Welcome back, " << visitor->name << "!\n";
            }

            roomsList.bookRoom(avail->data.id, id);
            break;
        }

        case 6: {
            
            cout << "Enter visitor ID checking out: ";
            int id = readNumber();
            if (id <= 0) {
                cout << "ID must be positive.\n";
                break;
            }

            listnode* visitorRoom = roomsList.findRoomByVisitor(id);
            if (visitorRoom == NULL) {
                cout << "This visitor is not currently checked in.\n";
                break;
            }
            if (checkoutStack.isFull()) {
                cout << "Checkout stack is full.\n";
                break;
            }

            string name;
            bstNode* visitor = search(visitorTree, id);
            if (visitor != NULL) {
                name = visitor->name;
                cout << "Visitor found in directory: " << name << "\n";
            } else {
                name = readText("Visitor not in directory. Enter visitor name: ");
            }

            cout << "Enter checkout time: ";
            double time = readDouble();
            if (time <= 0) {
                cout << "Checkout time must be greater than 0.\n";
                break;
            }

            roomsList.releaseRoom(visitorRoom->data.id);
            checkoutStack.push(id, name, time);
            cout << "Visitor check-out completed and pushed to stack.\n";
            break;
        }

        case 0:
            cout << "Goodbye.\n";
            break;

        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (mainChoice != 0);

    destroyTree(visitorTree);
    return 0;
}