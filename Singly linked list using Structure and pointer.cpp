#include <iostream>
using namespace std;

struct Node {
    int data;   // Stores the integer value of the node
    Node* next; // Stores the address of the next node
};

Node* head = NULL; // Points to the first node of the linked list

// 1. Inserts a new node at the beginning of the list
void insertAtBeginning() {
    Node* newNode = new Node;

    cout << "Enter data: ";
    cin >> newNode->data;

    newNode->next = head; // Point new node to the current head
    head = newNode;       // Update head to the new node

    cout << "NODE ADDED AT BEGINNING SUCCESSFULLY" << endl;
}

// 2. Inserts a new node at the end of the list
void insertAtEnd() {
    Node* newNode = new Node;

    cout << "Enter data: ";
    cin >> newNode->data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL) { // Traverse to the last node
            temp = temp->next;
        }
        temp->next = newNode;
    }

    cout << "NODE ADDED AT END SUCCESSFULLY" << endl;
}

// 3. Deletes the first node from the list
void deleteFromBeginning() {
    if (head == NULL) {
        cout << "LIST IS EMPTY - NOTHING TO DELETE" << endl;
        return;
    }

    Node* temp = head;
    head = head->next; // Move head to the second node
    cout << "DELETED NODE WITH DATA: " << temp->data << endl;
    delete temp;       // Free memory of the removed node
}

// 4. Searches for a specific value in the list
void searchNode() {
    if (head == NULL) {
        cout << "LIST IS EMPTY" << endl;
        return;
    }

    int key, pos = 1;
    cout << "Enter value to search: ";
    cin >> key;

    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == key) {
            cout << "ELEMENT " << key << " FOUND AT POSITION " << pos << endl;
            return;
        }
        temp = temp->next;
        pos++;
    }

    cout << "ELEMENT " << key << " NOT FOUND" << endl;
}

// 5. Displays all nodes in the linked list
void displayLinkedList() {
    cout << "LINKED LIST: ";

    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }

    cout << "NULL" << endl;
}

// Frees all dynamically allocated nodes before program termination
void freeList() {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    int choice;

    do {
        cout << "\n1. INSERT AT BEGINNING" << endl;
        cout << "2. INSERT AT END" << endl;
        cout << "3. DELETE FROM BEGINNING" << endl;
        cout << "4. SEARCH ELEMENT" << endl;
        cout << "5. DISPLAY LINKED LIST" << endl;
        cout << "6. EXIT" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                insertAtBeginning();
                break;

            case 2:
                insertAtEnd();
                break;

            case 3:
                deleteFromBeginning();
                break;

            case 4:
                searchNode();
                break;

            case 5:
                displayLinkedList();
                break;

            case 6:
                freeList();
                cout << "EXITING PROGRAM" << endl;
                break;

            default:
                cout << "INVALID CHOICE" << endl;
        }

    } while (choice != 6);

    return 0;
}
