# 🧩 Static Huffman Coding Algorithm

This project implements **Static Huffman Coding**, a data compression algorithm that assigns **variable-length binary codes** to characters based on their frequency of occurrence.  
It demonstrates deep understanding of **priority queues, binary trees, and encoding algorithms** in C++.

---

## 🚀 Features
- **Frequency Analysis:** Calculates character frequencies in a message.  
- **Priority Queue Construction:** Stores nodes in increasing order of frequency.  
- **Huffman Tree Generation:** Combines nodes iteratively into a binary tree with weighted edges.  
- **Variable-Length Encoding:** Assigns shorter codes to frequent characters, longer codes to rare ones.  
- **Prefix Property Validation:** Ensures no code is the prefix of another, allowing unique decoding.  
- **Compression Ratio Calculation:** Computes efficiency vs. 8-bit ASCII representation.

---

## 🧠 Learning Objectives
- Understand **lossless data compression** using Huffman encoding.  
- Learn to use **binary trees and queues** for encoding algorithms.  
- Strengthen skills in **C++ OOP, recursion, and algorithm design**.  
- Explore practical applications in **file compression and data transmission**.

---

## ⚙️ Algorithm Steps
1. **Count Frequency:** Analyze input text to count occurrences of each character.  
2. **Initialize Trees:** Create one-node binary trees for each character.  
3. **Build Priority Queue:** Insert trees sorted by frequency.  
4. **Construct Huffman Tree:**  
   - Dequeue two smallest trees.  
   - Combine them into a new parent node.  
   - Reinsert into the queue until one tree remains.  
5. **Assign Binary Codes:**  
   - Traverse the tree recursively.  
   - Assign `0` to left edges, `1` to right edges.  
6. **Encode Message:** Replace each character with its binary code.  
7. **Compute Compression Ratio:** Compare total compressed bits vs. original 8-bit ASCII data.

---

## 🧩 Example
For message:  
