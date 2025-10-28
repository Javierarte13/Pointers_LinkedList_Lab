#include "Inventory.h"
#include <iostream>
#include <algorithm>

// Constructor
Inventory::Inventory() : head(nullptr) {
    // Initialize head pointer to nullptr (empty list)
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    // Traverse the linked list and delete all nodes and books
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current->data; // Delete the Book object
        delete current;       // Delete the Node
        current = next;
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    // Create a new node
    Node* newNode = new Node;
    newNode->data = bookPtr;
    newNode->next = nullptr;

    // If list is empty or new book should be first
    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
    } else {
        // Traverse the list to find the correct insertion position
        Node* current = head;
        while (current->next != nullptr && current->next->data->getTitle() < bookPtr->getTitle()) {
            current = current->next;
        }
        // Insert the new node
        newNode->next = current->next;
        current->next = newNode;
    }

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    
    // Count books while traversing
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    
    std::cout << "Total books: " << count << "\n\n";
    
    // Traverse and display each book
    current = head;
    int bookNum = 1;
    while (current != nullptr) {
        std::cout << "Book #" << bookNum << ":\n";
        current->data->displayInfo();
        current = current->next;
        bookNum++;
    }
    std::cout << "\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    if (head == nullptr) {
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }

    // Special case: removing the head node
    if (head->data->getTitle() == title) {
        std::cout << "Removing book: " << head->data->getTitle() << "\n";
        Node* temp = head;
        head = head->next;
        delete temp->data; // Delete the Book object
        delete temp;       // Delete the Node
        return;
    }

    // Traverse to find the node to remove
    Node* current = head;
    while (current->next != nullptr && current->next->data->getTitle() != title) {
        current = current->next;
    }

    if (current->next != nullptr) {
        std::cout << "Removing book: " << current->next->data->getTitle() << "\n";
        Node* temp = current->next;
        current->next = temp->next;
        delete temp->data; // Delete the Book object
        delete temp;       // Delete the Node
    } else {
        std::cout << "Book '" << title << "' not found in inventory.\n";
    }
}

// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
        current = current->next;
    }
    return nullptr;
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}
