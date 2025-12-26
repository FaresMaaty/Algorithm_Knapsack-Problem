#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <chrono>

using namespace std;

// Struct for item, same as in algorithm1.cpp
struct Item {
    int val; // value
    int wt;  // weight
};

// The Dynamic Programming solution
// This is the standard bottom-up approach.
int knapsack_dp(const vector<Item>& items, int W) {
    int n = items.size();
    
    // Create a 2D array (table) for DP.
    // The size is (n+1) x (W+1).
    
    vector<vector<int>> K(n + 1, vector<int>(W + 1));

    // Build table K[][] in bottom up manner
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0) {
                // Base case: 0 items or 0 capacity means 0 value
                K[i][w] = 0;
            }
            else if (items[i-1].wt <= w) {
                // If item i can be included
                // Max of (include item i) or (exclude item i)
                // Note: items[i-1] because the DP table is 1-indexed for items
                K[i][w] = max(items[i-1].val + K[i-1][w - items[i-1].wt], K[i-1][w]);
            }
            else {
                // If item i cannot be included, just take the value from the previous row
                K[i][w] = K[i-1][w];
            }
        }
    }

    // The result is stored in the bottom-right corner of the table
    return K[n][W];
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

    int n, W;
    // Read N and W
    inputFile >> n >> W;
    
    // Read items
    vector<Item> items;
    for (int i = 0; i < n; ++i) {
        int v, w;
        inputFile >> v >> w;
        items.push_back({v, w});
    }
    
    // Start timing
    auto start = chrono::high_resolution_clock::now();

    // Call the function
    int max_val = knapsack_dp(items, W);

    // Stop timing
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

    // Print the result and time taken
    cout << "Max Value (DP): " << max_val << endl;
    cout << "Time taken (microseconds): " << duration.count() << endl;

    return 0;
}
