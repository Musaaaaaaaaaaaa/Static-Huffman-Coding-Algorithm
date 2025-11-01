//Moosa Shehzad Abbasi
//U37033529
//defines the HuffmanTree class that handles compression, serialization, and decompression using Huffman coding

#ifndef HUFFMANTREE_HPP
#define HUFFMANTREE_HPP

#include "HuffmanBase.hpp"
#include "HeapQueue.hpp"
#include <map>

class HuffmanTree : public HuffmanTreeBase {
private:
    size_t n;
    HuffmanNode* root;

public:
    std::string compress(const std::string inputStr) override;
    std::string serializeTree() const override;
    std::string decompress(const std::string inputCode, const std::string serializedTree) override;
    
    //generate Huffman codes for each character by traversing the tree
    void findCode(const HuffmanNode* node, std::map<char, std::string>& codeMap, std::string code) {
        if (node == nullptr) return;
        if (node->isLeaf()) {
            codeMap[node->getCharacter()] = code;
        }
        findCode(node->left, codeMap, code + "0");
        findCode(node->right, codeMap, code + "1");
    }

    //perform post-order traversal to serialize the Huffman tree into a string
    void serialize(const HuffmanNode* node, std::string& outString) const {
        if (node == nullptr) return;
        
        serialize(node->left, outString);
        serialize(node->right, outString);

        if (node->isLeaf()) {
            outString = outString + "L" + node->getCharacter();
        }
        if (node->isBranch()) {
            outString += "B";
        }
    }
};

#endif
