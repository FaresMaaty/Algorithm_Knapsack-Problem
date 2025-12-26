#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <chrono>

using namespace std;

// Struct to hold item details. Simple names.
struct Item {
    int val; // value
    int wt;  // weight
};


vector<Item> items;
int W; // Max capacity
int n; // Number of items

// The recursive brute force function
// It checks all possible subsets of items.
int knapsack_brute_force(int index, int current_weight) {
    // Base case: no more items to consider
    if (index == n) {
        return 0;
    }

    // Option 1: Skip the current item
    // This is the first recursive call, so it's the "skip" path
    int value_skip = knapsack_brute_force(index + 1, current_weight);

    // Option 2: Include the current item, if possible
    int value_take = 0;
    if (current_weight + items[index].wt <= W) {
        // We can take it, so add its value and move to the next item
        value_take = items[index].val + knapsack_brute_force(index + 1, current_weight + items[index].wt);
    }
    
    // Return the max of the two options
    return max(value_skip, value_take);
}


// This one is slightly less efficient because it recalculates the max value at every step
int knapsack_recursive(int i, int current_W) {
    if (i == n || current_W == 0) {
        return 0;
    }

    // If weight of the nth item is more than Knapsack capacity W, then
    // this item cannot be included in the optimal solution
    if (items[i].wt > current_W) {
        // Just skip it
        return knapsack_recursive(i + 1, current_W);
    }
    
    
    
    int result = max(items[i].val + knapsack_recursive(i + 1, current_W - items[i].wt),
                     knapsack_recursive(i + 1, current_W));
    
    
    // cout << "Checking item " << i << " with weight " << items[i].wt << endl; 
    
    return result;
}


int main(int argc, char* argv[]) {
    // Check if input file is provided
    if (argc != 2) {
        cout << "Usage: " << argv[0] << " <input_file>" << endl;
        return 1;
    }

    // Open the input file
    ifstream inputFile(argv[1]);
    if (!inputFile.is_open()) {
        cerr << "Error opening file: " << argv[1] << endl;
        return 1;
    }

    // Read N and W
    inputFile >> n >> W;
    
    // Read items
    for (int i = 0; i < n; ++i) {
        int v, w;
        inputFile >> v >> w;
        items.push_back({v, w});
    }
    
    // Start timing
    auto start = chrono::high_resolution_clock::now();

    // Call the function. Using the second, slightly less clean version.
    int max_val = knapsack_recursive(0, W);

    // Stop timing
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

    // Print the result and time taken
    cout << "Max Value (Brute Force): " << max_val << endl;
    cout << "Time taken (microseconds): " << duration.count() << endl;

    return 0;
}
