#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct CHECKOUTTIME
{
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
        if (isFull() || exists(visitorID) || checkoutTime <= 0)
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
};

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

string readText(const string& label) {
    string text;
    while (true) {
        cout << label;
        getline(cin, text);
        if (!text.empty())
            return text;
        cout << "This field cannot be empty.\n";
    }
}

int main() {
    Checkout c;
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
        cout << "8. Exit\n";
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
            if (c.exists(id)) {
                cout << "This ID already exists. Duplicate IDs are not allowed.\n";
                break;
            }
            string name = readText("Enter visitor name: ");
            cout << "Enter checkout time: ";
            double time = readDouble();
            if (time <= 0) {
                cout << "Checkout time must be greater than 0.\n";
                break;
            }
            if (c.push(id, name, time))
                cout << "Checkout recorded.\n";
            else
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
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}
