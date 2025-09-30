#include <bits/stdc++.h>
using namespace std;

// A Huffman tree node
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Comparator for priority queue (min-heap)
struct compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq; // smaller freq = higher priority
    }
};

// Traverse the Huffman Tree and store Huffman Codes in a map
void buildCodes(Node* root, string str, unordered_map<char, string>& huffmanCode) {
    if (!root) return;

    // leaf node
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
    }

    buildCodes(root->left, str + "0", huffmanCode);
    buildCodes(root->right, str + "1", huffmanCode);
}

// Main function to build Huffman Tree and generate codes
void HuffmanCoding(vector<char>& chars, vector<int>& freq) {
    int n = chars.size();

    // Create a min-heap (priority queue)
    priority_queue<Node*, vector<Node*>, compare> pq;

    for (int i = 0; i < n; i++) {
        pq.push(new Node(chars[i], freq[i]));
    }

    // Build Huffman Tree
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* merged = new Node('$', left->freq + right->freq);
        merged->left = left;
        merged->right = right;

        pq.push(merged);
    }

    // Root of Huffman Tree
    Node* root = pq.top();

    // Store codes
    unordered_map<char, string> huffmanCode;
    buildCodes(root, "", huffmanCode);

    cout << "Huffman Codes:\n";
    for (auto it : huffmanCode) {
        cout << it.first << " : " << it.second << "\n";
    }
}

int main() {
    int n;
    cout << "Enter number of characters: ";
    cin >> n;

    vector<char> chars(n);
    vector<int> freq(n);

    cout << "Enter characters: ";
    for (int i = 0; i < n; i++) cin >> chars[i];
    cout << "Enter frequencies: ";
    for (int i = 0; i < n; i++) cin >> freq[i];

    HuffmanCoding(chars, freq);

    return 0;
}
