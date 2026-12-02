#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

// part 1 - naive
// keep a hashmap counter, return the top k multiplied

// part 2 - add k top and bottom

int main () {

    ifstream in("test_final.txt");
    unordered_map<long long, long long> freq;
    
    long long id;
    while (in >> id) {
        ++freq[id];
    }

    using Node = pair<long long, long long>;
    priority_queue<Node> maxPQ;
    priority_queue<Node, vector<Node>, greater<Node>> minPQ;

    for (auto [id, count] : freq) {
        maxPQ.emplace(count, id);
        minPQ.emplace(count, id);
    }

    long long topProduct = 1;
    for (int i = 0; i < 3 && !maxPQ.empty(); ++i) {
        topProduct *= maxPQ.top().second;
        maxPQ.pop();
    }

    long long bottomProduct = 1;
    for (int i = 0; i < 3 && !minPQ.empty(); ++i) {
        bottomProduct *= minPQ.top().second;
        minPQ.pop();
    }
    
    long long topResult = (freq.empty() ? 0 : topProduct);
    long long bottomResult = (freq.empty() ? 0 : bottomProduct);
    cout << "Top k Product: " << topResult << endl;
    cout << "Bottom k Product: " << bottomResult << endl;
    return 0;
}
