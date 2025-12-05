// Serge Novikov 12/04/2025 Lab 14
#include <iostream>
#include <queue>
#include <unordered_map>
#include <string>
using namespace std;

// Creating a node structure
struct Node {
	char ch;
	int freq;
	Node* left;
	Node* right;
	Node(char c, int f, Node* l = nullptr, Node* r = nullptr) : ch(c), freq(f), left(l), right(r) {}
};

// Frequency table
unordered_map<char, int> buildFrequencyTable(const string& text) {
	unordered_map<char, int> table;
	for (char c : text) {
		table[c]++;
	}
	return table;
}

// Huffman tree from frequencies
Node* buildHuffmanTree(const unordered_map<char, int>& table) {
	struct Compare {
		bool operator()(Node* a, Node* b) {
			return a->freq > b->freq;
		}
	};

	priority_queue<Node*, vector<Node*>, Compare> pq;

	for (auto& p : table) {
		pq.push(new Node(p.first, p.second));
	}

	if (pq.size() == 1) {
		Node* only = pq.top();
		return new Node('\0', only->freq, only, nullptr);
	}

	while (pq.size() > 1) {
		Node* left = pq.top(); pq.pop();
		Node* right = pq.top(); pq.pop();
		Node* parent = new Node('\0', left->freq + right->freq, left, right);
		pq.push(parent);
	}

	return pq.top();
}

// Preorder traversal to generate Huffman codes
void generateCodes(Node* root, const string& prefix, unordered_map<char, string>& codes) {
	if (!root) return;

	if (!root->left && !root->right) {
		codes[root->ch] = prefix;		
		return;
	}

	generateCodes(root->left, prefix + "0", codes);	
	generateCodes(root->right, prefix + "1", codes);
}

// Convert text into bit string
struct CompressResult {
	string bitString;
	unordered_map<char, string> codes;
	unordered_map<char, int> frequencies;
};

CompressResult compress(const string& text) {
	CompressResult res;

	// Frequency table
	res.frequencies = buildFrequencyTable(text);

	// Huffman tree
	Node* root = buildHuffmanTree(res.frequencies);

	// Generate codes
	generateCodes(root, "", res.codes);

	// Convert text
	for (char c : text) {
		res.bitString += res.codes[c];
	}

	return res;
}

// Decompress bit string
string decompress(const string& bits, const unordered_map<char, string>& codes) {
	unordered_map<string, char> reverseTable;
	
	for (auto& p : codes) {
		reverseTable[p.second] = p.first;
	}

	string decompressed;
	string current;

	for (char b : bits) {
		current += b;		
		if (reverseTable.count(current)) {
			decompressed += reverseTable[current];
			current.clear();
		}
	}

	return decompressed;
}

// Print Huffman table
void printHuffmanTable(const unordered_map<char, int>& freq, const unordered_map<char, string>& codes) {
	cout << "Symbol\tFrequency\tCode\n";

	for (auto& p : freq) {
		char symbol = p.first;
		int frequency = p.second;
		string code = codes.at(symbol);

		if (symbol == ' ')
			cout << "space\t" << frequency << "\t\t" << code << "\n";
		else
			cout << symbol << "\t" << frequency << "\t\t" << code << "\n";
	}
}

int main() {
	// Example
	string example = "Hello World";
	cout << "\nExample: \"Hello World\"\n";
	CompressResult ex = compress(example);
	printHuffmanTable(ex.frequencies, ex.codes);
	cout << "\nCompressed bit string:\n" << ex.bitString << "\n";
	cout << "Decompressed text:\n" << decompress(ex.bitString, ex.codes) << "\n\n";

	// User input
	cout << "Enter text to compress: ";
	string userText;
	getline(cin, userText);
	CompressResult userResult = compress(userText);
	cout << "\nUser Input Results\n";
	printHuffmanTable(userResult.frequencies, userResult.codes);
	cout << "\nCompressed bit string:\n" << userResult.bitString << "\n";
	cout << "\nDecompressed text:\n" << decompress(userResult.bitString, userResult.codes) << "\n";

	return 0;
}