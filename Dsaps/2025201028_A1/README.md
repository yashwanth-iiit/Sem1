# Assignment 1

This repository contains solutions for three questions (Q1, Q2, Q3) as part of the DSAPS course assignment.

## Table of Contents

- [2025201028_A1_Q1](#2025201028_A1_Q1)
- [2025201028_A2_Q2](#2025201028_A1_Q2)
- [2025201028_A1_Q3](#2025201028_A1_Q3)

---

## 2025201028_A1_Q1
 
***Seam Carving*** - Applying seam carving technique for achieveing content-aware image resizing.

**Working**
- Makes use of OpenCV lib to process input image
- Gets the BGR matrix of the image and process it using the same logic
- A simple *energy* function is used based on the absolute differences of neighbouring pixels
- DP is applied to obtain a continous seam.
- Carving is done both vertically and horizontally
- For horizontally image is rotated and processed.


**Files:**  
- `2025201028_A1_Q1.cpp`

**Execution**
```bash
g++ 2025201028_A1_Q1.cpp -o seam $(pkg-config --cflags --libs opencv4)
./seam
```

---

## 2025201028_A1_Q2

**Description:**  
Implements Trie to achieve search, autocorrect and autocomplete features for strings

**Working**
- Create a class Trie as an array of pointers, each pointing to distinct alphabets
- O(n) search and insert can be achieved where n = string length
- For Autocorrect feature - dp technique of finding edit_distance = Levenshtein technique is made use of.
- Further the Levenshtein matrix is extended by 1-row at a time as we further go down the trie, to exploit the previouly constructed dp table

**Files:**  
- `2025201028_A1_Q2.cpp`

**Execution**
```bash
g++ 2025201028_A1_Q2.cpp -o trie
./trie
```

---

## 2025201028_A1_Q3

**Description:**  
Sillhouette Problem - implemets maps using AVL tree to find the borders

**Working**
- Binary search on Maps, and updating the interval fill help in arive at the right solution.
- Maps is implemented using AVL tree - self-balancing binary search tree
- In AVL - tree height difference b/w left and right subtree is atmost 1.
- Helps in achieving O(logn) search, insert, lower_bound operations.
- The final answer is just printed inOrder

**Files:**  
- `2025201028_A1_Q3.cpp`

**Execution**
```bash
g++ 2025201028_A1_Q3.cpp -o sill
./sill
```

---

## Author

Yashwanth BK  
2025201028
