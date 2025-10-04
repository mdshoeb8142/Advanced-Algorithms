#include <iostream>
#include <queue>
#include <vector>
#include <string>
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
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Recursive preorder traversal to print Huffman codes
void printCodes(Node* root, string code) {
    if (!root) return;

    // Leaf node (character found)
    if (root->ch != '$') {
        cout << root->ch << " : " << code << endl;
    }

    // Traverse left (append '0')
    printCodes(root->left, code + "0");
    // Traverse right (append '1')
    printCodes(root->right, code + "1");
}

// Function to build Huffman Tree and generate codes
void HuffmanCodes(string S, int f[], int n) {
    priority_queue<Node*, vector<Node*>, Compare> minHeap;

    // Step 1: Create a leaf node for each character and push it to minHeap
    for (int i = 0; i < n; i++) {
        minHeap.push(new Node(S[i], f[i]));
    }

    // Step 2: Build Huffman Tree
    while (minHeap.size() > 1) {
        Node* left = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();

        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        minHeap.push(newNode);
    }

    // Step 3: Print Huffman Codes using preorder traversal
    Node* root = minHeap.top();
    printCodes(root, "");
}

// Driver code
int main() {
    string S = "abcdef";
    int f[] = {5, 9, 12, 13, 16, 45};
    int n = S.size();

    HuffmanCodes(S, f, n);

    return 0;
}
