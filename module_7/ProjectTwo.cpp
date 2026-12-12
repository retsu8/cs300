//============================================================================
// Name        : HashTable.cpp
// Author      : William Paddock
// Version     : 1.0
// Copyright   : Copyright © 2023 SNHU COCE
// Description : 7-1 Project Two
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================

const unsigned int DEFAULT_SIZE = 179;

// define a structure to hold course information
struct Course {
	string courseId; // unique identifier
	string title;
	vector<string> prereq;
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
	// Define structures to hold course 
	struct Node {
		Course course;
		string key;
		Node *next;

		// default constructor
		Node() {
			key = "";
			next = nullptr;
		}

		// initialize with a course 
		Node(Course aCourse) : Node() {
			course = aCourse;
		}

		// initialize with a course and a key
		Node(Course aCourse, string aKey) : Node(aCourse) {
			key = aKey;
		}
	};

	unordered_map<string, Node> nodes;

	unsigned int tableSize = DEFAULT_SIZE;

	string hash(string key);

public:
	HashTable();
	HashTable(unsigned int size);
	virtual ~HashTable();
	void Insert(Course course);
	void PrintAll();
	void CleanPreReq();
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
	for (auto& [key, bucket] : nodes) {
		Node* current = bucket.next;
		while (current != nullptr) {
			Node* next = current->next;
			delete current;
			current = next;
		}
		bucket.next = nullptr;
	}
}

/**
 * Clean up the prereques for the hash table
 */
void HashTable::CleanPreReq(){
	for(auto& [key, bucket] : nodes) {
		Node* current = bucket.next;
		while (current != nullptr){
			vector<string> modify = current->course.prereq;
			for (size_t i; i < current->course.prereq.size(); i++){
				Course result = Search(current->course.prereq[i]); 
				if(result.courseId.empty()){
					erase(modify, current->course.prereq[i]);
				}
			}
			current->course.prereq = modify;
		}
	}

}

/**
 * Insert a bid
 *
 * @param bid The bid to insert
 */
void HashTable::Insert(Course course) {
	// Create an iterator to see if this course ID exists
	auto it = nodes.find(course.courseId);
	// if no entry found for the key
	// assign this node to the key position
	if (it == nodes.end()){
		nodes.try_emplace(course.courseId, course, course.courseId);
		return;
	}
	// There is a key in the position, get the node and add to the end
	Node& bucket = it->second;
	Node* current = &bucket;
	while(current-> next != nullptr) {
		current = current -> next;
	}

	// Add a new node to the current bucket
	current -> next = new Node(course, course.courseId);
}

/**
 * Print all bids
 */
void HashTable::PrintAll() {
	// Create a vector of keys to sort and print
	vector<string> keys;
	// Make sure we have the right size of vector
	keys.reserve(nodes.size());
	// Load the keys into the vector
	for(const auto&[key, value]: nodes){
		keys.push_back(key);
	}
	// sort the keys
	sort(keys.begin(), keys.end());

	// This logic prints all the bids from there buckets
	for (string key : keys){ 
		// We then get the buckets node in the list
		Node& bucket = nodes.at(key); 
		cout << bucket.course.courseId << ", " << bucket.course.title << endl;
		Node* current = bucket.next;

		while(current != nullptr){
			// Print the current course in node
			cout << current->course.courseId << ", " << current->course.title << endl;
			current = current->next;
		}
	}
	// Put in a seperator
	cout << endl;

}

/**
 * Search for the specified bidId
 *
 * @param courseId The course id to search for
 * return course
 */
Course HashTable::Search(string courseId) {
	// Search for the bidId
	Course course;
	// Find the courseId 
	auto it = nodes.find(courseId);
	if (it == nodes.end()){
		return course;
	}
	// Get the map from the bucket for the search; this is stored in second position
	Node& bucket = it->second;
	Node* current = &bucket;
	while(current != nullptr){
		// find the bid in question
		if (current -> course.courseId == courseId){
			// Return the course
			course = current -> course;
			break;
		}
		current = current -> next;
	}
	return course;
}

/*
 *Trim the returned content
 * 
 * @param string& text
 * return string
 */
 string trim(const string& text) {
	 //Remove the extra whitespace
	const std::string whitespace = " \t\r\n";
	// Remove any whitespace from text
	const std::size_t start = text.find_first_not_of(whitespace);
	
	// return empty if nothing in string
	if (start == std::string::npos) {
		return "";
	}
	
	// Subtract the whitespace from the final text and return
	const std::size_t end = text.find_last_not_of(whitespace);
	return text.substr(start, end - start + 1);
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
	// Setup a copy of the vector to sort
	vector<string> sorted_pre = course.prereq;
	sort(sorted_pre.begin(), sorted_pre.end());
	// Print the course title
	cout << course.courseId << ", " << course.title << endl;
	// Then print the prereqs if there are any
	if(sorted_pre.size() > 0){
		cout << "Prerequisites: ";
	}
	for (size_t i = 0; i < sorted_pre.size(); ++i){
		cout << sorted_pre[i];
		if (i != course.prereq.size()-1){
			cout << ", ";
		}	
	}
	cout << endl << endl;
	return;
}

/**
 * normalize the id case of string
 *
 * @param text; the string to uppercase
 * returns the void string in updercase
 */
string normalizeId(string id) {
	transform(id.begin(), id.end(), id.begin(),
		[](unsigned char c) {
			return static_cast<char>(toupper(c));
		});
	return id;
}

/* Splits one CSV row, supporting quoted fields, commas inside quotes,
* and escaped quotes ("").
* 
* @param line; the line to parse
* returns a vector of strings; IE CSV row
*/
vector<string> parseCsvLine(const string& line) {
	vector<string> fields;
	string field;
	bool insideQuotes = false;

	// Parse the given csv fields and put them into a reow to return
	for (size_t i = 0; i < line.size(); ++i) {
		const char c = line[i];

		if (c == '"') {
			if (insideQuotes && i + 1 < line.size() && line[i + 1] == '"') {
				field += '"';
				++i;
			} else {
				insideQuotes = !insideQuotes;
			}
		} else if (c == ',' && !insideQuotes) {
			fields.push_back(trim(field));
			field.clear();
		} else {
			field += c;
		}
	}

	fields.push_back(trim(field));
	return fields;
}


/**
 * Load a CSV file containing bids into a container
 *
 * @param csvPath the path to the CSV file to load
 * @return a container holding all the bids read
 */
void loadCourses(string csvPath, HashTable* hashTable) {
	cout << "Loading CSV file " << csvPath << endl << endl;
	try {

		// initialize the CSV Parser using the given path
		ifstream input(csvPath);

		if (!input) {
			cerr << "Could not open CSV file: " << csvPath << '\n';
		}

		string line;
		size_t lineNumber = 0;

		while (getline(input, line)) {
			++lineNumber;

			if (trim(line).empty()) {
				continue;
			}

			const vector<string> fields = parseCsvLine(line);

			if (fields.size() < 2) {
				cerr << "Skipping invalid row " << lineNumber
				<< ": expected at least a course ID and title.\n";
				continue;
			}

			Course course;
			course.courseId = fields[0];
			course.title = fields[1];

			for (size_t i = 2; i < fields.size(); ++i) {
				if (!fields[i].empty()) {
					course.prereq.push_back(fields[i]);
				}
			}

			if (normalizeId(course.courseId).empty()) {
				cerr << "Skipping row " << lineNumber
				<< ": course ID is empty.\n";
				continue;
			}

			hashTable->Insert(move(course));
		}
	} catch (const exception& e) {
		cerr << "Error loading courses: " << e.what() << '\n';
	}
}

/**
 * The one and only main() method
 *
 * @param int argc, char* argv[] from connad line
 */
int main(int argc, char* argv[]) {

	// process command line arguments
	string csvPath, courseKey;
	switch (argc) {
	case 2:
		csvPath = argv[1];
		courseKey = "CSCI400";
		break;
	case 3:
		csvPath = argv[1];
		courseKey = argv[2];
		break;
	default:
		csvPath = "input.csv";
		courseKey = "CSCI400";
	}

	// Define a hash table to hold all the bids
	HashTable* courseTable;

	Course course;
	courseTable = new HashTable();
	
	cout << "Welcome to the course planner." << endl;
	int choice = 0;
	while (choice != 9) {
		cout << "  1. Load Data Structure." << endl;
		cout << "  2. Print Course List" << endl;
		cout << "  3. Print Course" << endl;
		cout << "  9. Exit" << endl;
		cout << "What would you like to do: " << endl;
		cin >> choice;

		// Making sure CIN is clear for later
		cin.clear();
		switch (choice) {

		case 1:
			// Complete the method call to load the course
			loadCourses(csvPath, courseTable);
			// Clean the loaded data
			courseTable->CleanPreReq();
			break;

		case 2:
			cout << "Here is a sample schedule:" << endl << endl;
			courseTable->PrintAll();
			break;

		case 3:
			cout << "What course do you want?";
			cin >> courseKey;
			// Upper the string to accept input
			courseKey = normalizeId(courseKey);
			// Found our string lets print it
			course = courseTable->Search(courseKey);
			if (!course.courseId.empty()) {
				displayCourse(course);
			} else {
				cout << "Course Id " << courseKey << " not found." << endl << endl;
			}
			// Clear the buffer to avoid loops
			cin.clear();
			break;

		default:
			if (choice != 9){
				cout << choice << " is not a valid option." << endl;
			}
		}
		// clear the cin buffer so that the menu does not loop 
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	cout << "Thank you for using the course planner!" << endl;

	return 0;
}
