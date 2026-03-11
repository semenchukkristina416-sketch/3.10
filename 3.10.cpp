#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Node {
    string word;
    int count;
    vector<Node*> children;
    Node(string w, int c) : word(w), count(c) {}
};

string cleanWord(string s) {
    string res = "";
    for (char c : s) {
        if (!ispunct(c)) res += tolower(c);
    }
    return res;
}

void printTree(Node* root, int level = 0) {
    if (!root) return;
    for (int i = 0; i < level; i++) cout << "    ";
    cout << "|-- " << root->word << " [" << root->count << "]" << endl;
    for (Node* child : root->children) {
        printTree(child, level + 1);
    }
}

void clearTree(Node* root) {
    for (Node* child : root->children) clearTree(child);
    delete root;
}

int main() {
    ifstream file("text.txt");
    if (!file.is_open()) {
        cout << "Fail 'text.txt' ne znaydeno!" << endl;
        return 1;
    }

    map<string, int> counts;
    string w;
    while (file >> w) {
        string cleaned = cleanWord(w);
        if (!cleaned.empty()) counts[cleaned]++;
    }
    file.close();

   
    vector<pair<int, string>> freq;
    for (auto const& p : counts)
        freq.push_back({ p.second, p.first });
    sort(freq.rbegin(), freq.rend());

    if (freq.empty()) return 0;

    
    Node* root = new Node(freq[0].second, freq[0].first);
    vector<Node*> levels; 
    levels.push_back(root);

    for (size_t i = 1; i < freq.size(); i++) {
        Node* newNode = new Node(freq[i].second, freq[i].first);
        bool attached = false;

        
        for (int j = (int)levels.size() - 1; j >= 0; j--) {
            if (levels[j]->count > newNode->count) {
                levels[j]->children.push_back(newNode);
                attached = true;
                break;
            }
        }

        
        if (!attached) root->children.push_back(newNode);

        levels.push_back(newNode);
    }

    cout << "Derevo sliv (slovo [kilkist]):" << endl;
    cout << "-----------------------------" << endl;
    printTree(root);

    clearTree(root);
    return 0;
}