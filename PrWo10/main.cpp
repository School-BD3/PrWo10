#include <iostream>
#include <limits>
using namespace std;

struct List {
    int x;
    List* next;
};

List* head = nullptr;

// ===== SAFE INPUT =====
int safeInput() {
    int value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again: ";
    }
    return value;
}

// ===== ADD FUNCTIONS =====

void addBegin(int value) {
    List* temp = new List;
    temp->x = value;
    temp->next = head;
    head = temp;
}

void addEnd(int value) {
    List* temp = new List;
    temp->x = value;
    temp->next = nullptr;

    if (head == nullptr) {
        head = temp;
        return;
    }

    List* cur = head;
    while (cur->next != nullptr)
        cur = cur->next;

    cur->next = temp;
}

void addByIndex(int index, int value) {
    if (index <= 0 || head == nullptr) {
        addBegin(value);
        return;
    }

    List* cur = head;
    int i = 0;

    while (cur->next != nullptr && i < index - 1) {
        cur = cur->next;
        i++;
    }

    List* temp = new List;
    temp->x = value;
    temp->next = cur->next;
    cur->next = temp;
}

void addByKey(int key, int value) {
    List* cur = head;

    while (cur != nullptr && cur->x != key)
        cur = cur->next;

    if (cur == nullptr) {
        cout << "Key not found. Element not added.\n";
        return;
    }

    List* temp = new List;
    temp->x = value;
    temp->next = cur->next;
    cur->next = temp;
}

// ===== REMOVE FUNCTIONS =====

void removeBegin() {
    if (head == nullptr) {
        cout << "List is empty\n";
        return;
    }

    List* temp = head;
    head = head->next;
    delete temp;
}

void removeEnd() {
    if (head == nullptr) {
        cout << "List is empty\n";
        return;
    }

    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }

    List* cur = head;

    while (cur->next->next != nullptr)
        cur = cur->next;

    delete cur->next;
    cur->next = nullptr;
}

void removeByKey(int key) {
    if (head == nullptr) {
        cout << "List is empty\n";
        return;
    }

    if (head->x == key) {
        removeBegin();
        return;
    }

    List* cur = head;

    while (cur->next != nullptr && cur->next->x != key)
        cur = cur->next;

    if (cur->next == nullptr) {
        cout << "Key not found\n";
        return;
    }

    List* temp = cur->next;
    cur->next = temp->next;
    delete temp;
}

// ===== OUTPUT =====

void showList() {
    if (head == nullptr) {
        cout << "List is empty\n";
        return;
    }

    List* cur = head;

    cout << "List: ";
    while (cur != nullptr) {
        cout << cur->x << " ";
        cur = cur->next;
    }
    cout << endl;
}

// ===== CLEAN MEMORY =====

void freeList() {
    while (head != nullptr) {
        List* temp = head;
        head = head->next;
        delete temp;
    }
}

// ===== MENU =====

void menu() {
    cout << "\n===== MENU =====\n";
    cout << "1. Add to end (create)\n";
    cout << "2. Show list\n";
    cout << "3. Add to begin\n";
    cout << "4. Add to end\n";
    cout << "5. Add by index\n";
    cout << "6. Add by key\n";
    cout << "7. Remove from begin\n";
    cout << "8. Remove from end\n";
    cout << "9. Remove by key\n";
    cout << "10. Exit\n";
    cout << "Choice: ";
}

// ===== MAIN =====

int main() {
    int choice;

    do {
        menu();
        choice = safeInput();

        int value, index, key;

        switch (choice) {

        case 1:
            cout << "Value: ";
            value = safeInput();
            addEnd(value);
            break;

        case 2:
            showList();
            break;

        case 3:
            cout << "Value: ";
            value = safeInput();
            addBegin(value);
            break;

        case 4:
            cout << "Value: ";
            value = safeInput();
            addEnd(value);
            break;

        case 5:
            cout << "Index: ";
            index = safeInput();
            cout << "Value: ";
            value = safeInput();
            addByIndex(index, value);
            break;

        case 6:
            cout << "Key: ";
            key = safeInput();
            cout << "Value: ";
            value = safeInput();
            addByKey(key, value);
            break;

        case 7:
            removeBegin();
            break;

        case 8:
            removeEnd();
            break;

        case 9:
            cout << "Key: ";
            key = safeInput();
            removeByKey(key);
            break;

        case 10:
            freeList();
            cout << "Memory cleared. Exit.\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 10);

    return 0;
}