#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>

using namespace std;

/**
 * Define a struct Task to represent a task in the priority task manager.
 * The struct should have the following attributes:
 * priority (int): The priority level of the task (higher numbers indicate higher priority).
 * description (std::string): A brief description of the task.
 */
struct Task {
    int priority;
    string description; 
};

/**
 * Define a class Heap to represent the max-heap structure.
 * The class should have the following private attributes:
 * heap (std::vector<Task>): A vector to store the tasks in the heap.
 * Implement the following public methods:
 * insert(Task t): Inserts a new task into the heap.
 * extractMax(): Extracts and returns the task with the highest priority. Throw an exception if the heap is empty.
 * peekMax(): Returns the task with the highest priority without removing it. Throw an exception if the heap is empty.
 * displayHeap(): Displays all tasks in the heap. The display doesn't have to be in any specific order.
 */
class Heap {

    vector<Task> heap; 

public:
    void insert(const Task& t) {
        heap.push_back(t);
        
        size_t i = (heap.size() - 1); 

        while (i > 0) {
            bool swapped = false; 
            size_t parent = (i - 1) / 2;
            if (heap[i].priority > heap[parent].priority) {
                Task temp = heap[i];
                heap[i] = heap[parent];
                heap[parent] = temp; 
                swapped = true; 
            }
            if (!swapped) {
                break;
            } else i = parent;
        }
        
    } 

    Task extractMax() {
        if (heap.empty()) {
            throw runtime_error("Heap is empty");
        }
        Task max = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back(); 
        
        size_t i = 0;
        size_t end = heap.size(); 
        

        while (i < end) {
            size_t leftChild = i * 2 + 1;
            size_t rightChild = i * 2 + 2;

            bool swapped = false;

            if (leftChild >= end) break;

            size_t larger = leftChild;
            
            if (rightChild < end && heap[rightChild].priority > heap[larger].priority) {
                larger = rightChild; 
            }
            if (heap[i].priority < heap[larger].priority) {
                Task temp = heap[i];
                heap[i] = heap[larger];
                heap[larger] = temp;
                swapped = true;  
            }
            if (!swapped) break;
            i = larger; 
        }
        return max; 
    }

    Task peekMax() {
        if (heap.empty()) {
            throw runtime_error("Heap is empty");
        }
        Task t = heap[0];
        return t; 
    } 
    void displayHeap() {
        if (heap.empty()) {
            throw runtime_error("Heap is empty");
        }
        cout << "Tasks in the Heap: " << endl; 
        for (size_t i = 0; i < heap.size(); i++) {
            cout << "Priority: " << heap[i].priority << ", " << "Description: " << heap[i].description << endl; 
        }
    } 
};

int main() {
    /**
     * Create an instance of Heap and insert the following tasks with priority levels:
     * 5, "Complete C++ Assignment"
     * 3, "Prepare Presentation"
     * 8, "Attend Team Meeting"
     * 1, "Reply to Emails"
     * 6, "Review Code"
     * Print a message each time a task is added to the heap.
     */
    Heap h; 
    
    Task t1{5, "Complete C++ Assignment"};
    h.insert(t1);
    cout << "Task '" << t1.description << "' added with priority " << t1.priority << endl; 
    Task t2{3, "Prepare Presentation"};
    h.insert(t2);
    cout << "Task '" << t2.description << "' added with priority " << t2.priority << endl; 
    Task t3{8, "Attend Team Meeting"};
    h.insert(t3);
    cout << "Task '" << t3.description << "' added with priority " << t3.priority << endl; 
    Task t4{1, "Reply to Emails"};
    h.insert(t4);
    cout << "Task '" << t4.description << "' added with priority " << t4.priority << endl; 
    Task t5{6, "Review Code"};
    h.insert(t5);
    cout << "Task '" << t5.description << "' added with priority " << t5.priority << endl; 

    /**
     * Use the peekMax() method to check the task with the highest priority without removing it from the heap.
     * Handle any exceptions that might occur.
     */
    try {
        Task t = h.peekMax(); 
        cout << "Next Task to handle (without removing): " << t.description << " (Priority: " << t.priority << ") " << endl; 
    } catch(const runtime_error& e) {
        cerr << "ERROR: " << e.what() << endl; 
    }

    /**
     * Use the displayHeap() method to display all tasks in the heap.
     */
    try {
        h.displayHeap();
    } catch(const runtime_error& e) {
        cerr << "ERROR: " << e.what() << endl; 
    }

    /**
     * Use the extractMax() method to extract the task with the highest priority and display it.
     * Repeat this process until the heap is empty and handle any exceptions that might occur.
     */
    while(true) {
        try {
            Task t = h.extractMax();
            cout << "Next Task: " << t.description << " (Priority: " << t.priority << ")" << endl; 
        }catch (const runtime_error& e) {
            cerr << "ERROR: " << e.what() << endl; 
            break; 
        }
        
    }
}
