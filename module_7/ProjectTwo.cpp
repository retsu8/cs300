//============================================================================
// Name        : HashTable.cpp
// Author      : Your Name
// Version     : 1.0
// Copyright   : Copyright © 2023 SNHU COCE
// Description : Lab 4-2 Hash Table
//============================================================================

#include <algorithm>
#include <climits>
#include <iostream>
#include <string> // atoi
#include <time.h>

#include "CSVparser.hpp"

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================

const unsigned int DEFAULT_SIZE = 179;

// forward declarations
double strToDouble(string str, char ch);

// define a structure to hold bid information
struct Course {
    string courseId; // unique identifier
    string title;
    vector <string> prereq;
};

//============================================================================
// Hash Table class definition
//============================================================================

/**
 * Define a class containing data members and methods to
 * implement a hash table with chaining.
 */
class HashTable {

private:
    // Define structures to hold bids
    struct Node {
        Course course;
        unsigned string key;
        Node *next;

        // default constructor
        Node() {
            key = nullptr;
            next = nullptr;
        }

        // initialize with a bid
        Node(Course aCourse) : Node() {
            course = aCourse;
        }

        // initialize with a bid and a key
        Node(Course aCourse, string aKey) : Node(aCourse) {
            key = aKey;
        }
    };

    vector<Node> nodes;

    unsigned int tableSize = DEFAULT_SIZE;

    unsigned string hash(string key);

public:
    HashTable();
    HashTable(unsigned int size);
    virtual ~HashTable();
    void Insert(Course course);
    void PrintAll();
    void Remove(string courseId);
    Course Search(string courseId);
    size_t Size();
};

/**
 * Default constructor
 */
HashTable::HashTable() 
    :HashTable(DEFAULT_SIZE){
    // Set the default size to DEFAULT_SIZE
}

/**
 * Constructor for specifying size of the table
 * Use to improve efficiency of hashing algorithm
 * by reducing collisions without wasting memory.
 */
HashTable::HashTable(unsigned int size)
    // nodes and tableSize set via default constructure
    : nodes(size == 0 ? DEFAULT_SIZE : size),
     tableSize(size == 0 ? DEFAULT_SIZE : size) {
}


/**
 * Destructor
 */
HashTable::~HashTable() {
    // erase nodes beginning
    for(Node& bucket: nodes){
        // Set next bucket for clearing
        Node* current = bucket.next;

        while(current != nullptr){
            // Create the next node to store this node
            Node* next = current->next;
            // Delete current node
            delete current;
            current = next;
        }

        // Drop the bucket next pointer to clear the buckets list
        bucket.next = nullptr;
        // Set the key back to the unit max to mark as empty
        bucket.key = nullptr;
    }
}

/**
 * Calculate the hash value of a given key.
 * Note that key is specifically defined as
 * unsigned int to prevent undefined results
 * of a negative list index.
 *
 * @param key The key to hash
 * @return The calculated hash
 */
string HashTable::hash(string key) {
    // return key / tableSize for hash
    return key;
}

/**
 * Insert a bid
 *
 * @param bid The bid to insert
 */
void HashTable::Insert(Course course) {
    // create the key for the given bid
    // retrieve node using key
    string idx = hash(stoi(course.courseId));
    // Add or create a new node
    Node& bucket = nodes[idx];
    // if no entry found for the key
    // assign this node to the key position
    if ( bucket.key == nullptr){
        bucket.course = course;
        bucket.key = idx;
        return;
    }
    // running for loop while to append bid if found
    Node* current = &bucket;
    while(current-> next != nullptr) {
        current = current -> next;
    }

    // Add a new node to the current bucket
    current -> next = new Node(course, idx);
}

/**
 * Print all bids
 */
void HashTable::PrintAll() {
    // This logic prints all the bids from there buckets
    for(Node& bucket: nodes){
        // We then get the buckets node in the list
        Node* current = bucket.next;

        while(current != nullptr){
            // Print the current bid
            cout << current -> course.courseId << ", " << current -> course.title << endl;
	    
            // Create the next node to store this node
            current = current->next;
        }
    }

}

/**
 * Remove a bid
 *
 * @param bidId The bid id to search for
 */
void HashTable::Remove(string courseId) {
    // Look the buckets and check all nodes
    string idx = hash(courseId);
    Node& bucket = nodes[idx];
    // Check to see if the bucket is empty        
    if (bucket.key == nullptr) {
        return; // Bucket is empty
    }

    // set the previus and current
    Node* previous = nullptr;
    Node* current = &bucket;

    // Set this to the next bucket temp to have a reference point for buckets
    Node* temp = bucket.next;

    // Use our tempt bucket to check if the head is what we want
    if (temp != nullptr && temp->course.courseId == courseId) {
        // remove the bucket head
        bucket.next = temp->next;
        delete temp;
    }
    while (current != nullptr) {
        if (current->course.courseId == courseId) {
            // make sure previus already exists
            if (previous != nullptr) {
                // Check and remove the found course id
                previous->next = current->next;
                delete current;
            }
            break;
        }

        // the previus to current and set current to next for next loop
        previous = current;
        current = current->next;
    }
}

/**
 * Search for the specified courseId
 *
 * @param courseId The course id to search for
 */
Bid HashTable::Search(string courseId) {
    // Search for the bidId
    Course course;
    string idx = hash(courseId);
    Node& bucket = nodes[idx];        
    Node* current = &bucket;
    while(current != nullptr){
        // find the bid in question
        if (current -> course.courseId == courseId){
            // Return the bid
            course = current -> course;
            break;
        }
        current = current -> next;
    }
    return course;
}

//============================================================================
// Static methods used for testing
//============================================================================

/**
 * Display the bid information to the console (std::out)
 *
 * @param bid struct containing the bid info
 */
void displayCourse(Course course) {
    cout << course.courseId << ": " << course.title << endl;
    for (int i; i++; i<= course.prereq.size()){
    	cout << course.prereq[i];
	if (i -1 != course.prereq.size()){
		cout << ", ";
	}
    }
    cout << endl;
    return;
}

/**
 * Load a CSV file containing bids into a container
 *
 * @param csvPath the path to the CSV file to load
 * @return a container holding all the bids read
 */
void loadCourses(string csvPath, HashTable* hashTable) {
    cout << "Loading CSV file " << csvPath << endl;

    // initialize the CSV Parser using the given path
    csv::Parser file = csv::Parser(csvPath);

    // read and display header row - optional
    vector<string> header = file.getHeader();
    for (auto const& c : header) {
        cout << c << " | ";
    }
    cout << "" << endl;

    try {
        // loop to read rows of a CSV file
        for (unsigned int i = 0; i < file.rowCount(); i++) {

            // Create a data structure and add to the collection of bids
            Course course;
            course.courseId = file[i][0];
            course.title = file[i][1];
            for (int j = 0; j < file[i].size(); j++){
	    	course.prereq.push_back(file[i][j]);
	    }
            // push this bid to the end
            hashTable->Insert(course);
        }
    } catch (csv::Error &e) {
        std::cerr << e.what() << std::endl;
    }
}

/**
 * Simple C function to convert a string to a double
 * after stripping out unwanted char
 *
 * credit: http://stackoverflow.com/a/24875936
 *
 * @param ch The character to strip out
 */
double strToDouble(string str, char ch) {
    str.erase(remove(str.begin(), str.end(), ch), str.end());
    return atof(str.c_str());
}

/**
 * The one and only main() method
 */
int main(int argc, char* argv[]) {

    // process command line arguments
    string csvPath, courseKey;
    switch (argc) {
    case 2:
        csvPath = argv[1];
        courseKey = "csci300";
        break;
    case 3:
        csvPath = argv[1];
        courseKey = argv[2];
        break;
    default:
        csvPath = "input.csv";
        courseKey = "csci301";
    }

    // Define a timer variable
    clock_t ticks;

    // Define a hash table to hold all the bids
    HashTable* courseTable;

    Course course;
    courseTable = new HashTable();
    
    int choice = 0;
    cout << "Welcome to the course planner" << endl; 
    while (choice != 9) {
        cout << "Menu:" << endl;
        cout << "  1. Load data Structure" << endl;
        cout << "  2. Print Course List" << endl;
        cout << "  3. Print Course" << endl;
        cout << "  9. Exit" << endl;
        cout << "What would you like to do? ";
        cin >> choice;

        switch (choice) {

        case 1:
            
            // Initialize a timer variable before loading bids
            ticks = clock();

            // Complete the method call to load the bids
            loadCourses(csvPath, courseTable);

            // Calculate elapsed time and display result
            ticks = clock() - ticks; // current clock ticks minus starting clock ticks
            cout << "time: " << ticks << " clock ticks" << endl;
            cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds" << endl;
            break;

        case 2:
            courseTable->PrintAll();
            break;

        case 3:
	    cout << "What course do you want to know more about?"
	    cin >> courseKey;
            course = courseTable->Search(courseKey);
            // Display the course
	    if (!course.courseId.empty()) {
                displayCourse(course);
            } else {
                cout << "Course Id " << courseKey << " not found." << endl;
            }
	    break;
	default:
	    cout << choice << " is not a valid option." << endl;
        }
    }

    cout << "Thank you for using the course planner!" << endl;

    return 0;
}
