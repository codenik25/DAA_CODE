#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter maximum capacity of knapsack: ";
    cin >> W;

    vector<int> profit(n), weight(n);
    cout << "Enter profits: ";
    for (int i = 0; i < n; i++) cin >> profit[i];
    cout << "Enter weights: ";
    for (int i = 0; i < n; i++) cin >> weight[i];

    // Calculate profit/weight ratio
    vector<pair<double, int>> ratio(n);
    for (int i = 0; i < n; i++) {
        ratio[i] = {(double)profit[i] / weight[i], i};
    }

    // Sort by ratio (descending)
    sort(ratio.rbegin(), ratio.rend());

    double maxProfit = 0.0;

    for (int i = 0; i < n; i++) {
        int idx = ratio[i].second;
        if (weight[idx] <= W) {
            // take full item
            W -= weight[idx];
            maxProfit += profit[idx];
        } else {
            // take fraction of item
            maxProfit += profit[idx] * ((double)W / weight[idx]);
            break; // bag full
        }
    }

    cout << "Maximum Profit = " << maxProfit << endl;
    return 0;
}
