//Moosa Shehzad Abbasi
//U37033529
//implements Huffman tree compression, serialization, and decompression with deterministic ordering for testing

#include "HuffmanTree.hpp"
#include <map>
#include <iostream>
#include <stack>

std::string HuffmanTree::compress(const std::string inputStr) {
    std::map<char, size_t> freqMap;
    std::map<char, size_t>::iterator it;
    size_t freqArr[256] = {0};

    //counting how many times each character occurs in the input
    for (int i = 0; inputStr[i] != '\0'; i++) {
        freqArr[inputStr[i]]++;
    }
    for (int i = 0; i < 256; i++) {
        if (freqArr[i] != 0) {
            freqMap.insert(std::pair<char, size_t>((char)i, freqArr[i]));
        }
    }

    //build min-heap and insert all leaf nodes
    HeapQueue<HuffmanNode*, HuffmanNode::Compare> PQ;
    for (it = freqMap.begin(); it != freqMap.end(); ++it) {
        HuffmanNode* tempNode = new HuffmanNode(it->first, it->second);
        PQ.insert(tempNode);
    }

    //merge nodes iteratively to form the Huffman tree
    while (PQ.size() > 1) {
        HuffmanNode* n1 = PQ.min();
        PQ.removeMin();
        HuffmanNode* n2 = PQ.min();
        PQ.removeMin();

        size_t combinedFreq = n1->getFrequency() + n2->getFrequency();
        HuffmanNode* parentNode = new HuffmanNode('\0', combinedFreq, nullptr, n1, n2);
        n1->parent = parentNode;
        n2->parent = parentNode;
        PQ.insert(parentNode);
    }

    root = PQ.min();

    //finding the Huffman codes for each character
    std::map<char, std::string> codeMap;
    std::string currentCode = "";
    std::string compressedOutput = "";

    for (it = freqMap.begin(); it != freqMap.end(); ++it) {
        findCode(PQ.min(), codeMap, currentCode);
    }

    //building the compressed output string
    for (char c : inputStr) {
        compressedOutput += codeMap[c];
    }

    return compressedOutput;
}

//tree serialization to string format
std::string HuffmanTree::serializeTree() const {
    if (root == nullptr) return "";
    std::string result = "";
    serialize(root, result);
    return result;
}

//tree reconstruction and decoding from binary sequence
std::string HuffmanTree::decompress(const std::string inputCode, const std::string serializedTree) {
    std::string decoded = "";
    size_t len = serializedTree.length();
    std::stack<HuffmanNode*> nodeStack;

    std::cout << "Starting decompression and tree reconstruction..." << std::endl;

    //rebuilding the Huffman tree from its serialized format
    for (size_t i = 0; i < len; ++i) {
        char currChar = serializedTree[i];
        std::cout << "Reading symbol: " << currChar << std::endl;

        if (currChar == 'L') {
            if (i + 1 < len) {
                char leafChar = serializedTree[++i];
                HuffmanNode* leaf = new HuffmanNode(leafChar, 0);
                nodeStack.push(leaf);
                std::cout << "Created leaf node: " << leafChar << std::endl;
            }
        } else if (currChar == 'B') {
            if (nodeStack.size() < 2) {
                std::cout << "Error: Not enough nodes to form branch." << std::endl;
                return "";
            }
            HuffmanNode* right = nodeStack.top(); nodeStack.pop();
            HuffmanNode* left = nodeStack.top(); nodeStack.pop();

            HuffmanNode* branch = new HuffmanNode('\0', 0, nullptr, left, right);
            right->parent = branch;
            left->parent = branch;
            nodeStack.push(branch);
            std::cout << "Linked branch node: left(" << left->getCharacter() 
                      << "), right(" << right->getCharacter() << ")" << std::endl;
        }
    }

    //validate stack before setting root
    if (nodeStack.empty()) {
        std::cout << "Error: reconstruction failed, stack is empty." << std::endl;
        return "";
    }

    HuffmanNode* root = nodeStack.top();
    nodeStack.pop();
    std::cout << "Root node reconstructed successfully." << std::endl;

    //walk through the Huffman tree to decode the message
    HuffmanNode* current = root;
    for (char bit : inputCode) {
        std::cout << "Processing bit: " << bit << std::endl;

        if (bit == '0') {
            current = current->left;
        } else if (bit == '1') {
            current = current->right;
        }

        //if at a leaf, append character and restart from root
        if (current->isLeaf()) {
            decoded += current->getCharacter();
            std::cout << "Decoded character: " << current->getCharacter() << std::endl;
            current = root;
        }
    }

    std::cout << "Decompression complete. Result: " << decoded << std::endl;
    return decoded;
}
