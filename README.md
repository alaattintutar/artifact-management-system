<div align="center">
  
# 🏺 Artifact Management System

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Algorithms](https://img.shields.io/badge/Red--Black%20Tree-Advanced-red?style=for-the-badge)
![Algorithms](https://img.shields.io/badge/AVL%20Tree-Log(N)-yellow?style=for-the-badge)

*A high-performance query system powered by complex self-balancing trees.*

</div>

## 📌 Overview
The **Artifact Management System** is the crown jewel of applied data structures. Designed as an archival tracking system for researchers and historical items, this application avoids standard maps and arrays. Instead, it proves mastery over C++ memory and pointers by implementing deeply complex self-balancing **AVL Trees** and **Red-Black Trees** entirely from scratch.

## ✨ Core Features
- 🌲 **AVL Tree Engine:** Indexes thousands of `Artifact` details. Guaranteed $O(\log n)$ bounds on search, assignment, and retrieval operations via automatic re-balancing.
- 🔴⚫ **Red-Black Tree Engine:** Maps out the `Researcher` database. Expertly handles dynamic color-flipping, left/right sub-tree rotations, and strict enforcement of Red-Black properties on every insertion/deletion.
- 🧠 **Recursive Traversals:** Flawless implementation of depth algorithms—utilizing `Pre-order` traversal to retrieve researcher stats, and `Post-order` traversals to query items by Rarity.
- 💼 **Business Logic:** An overarching `ArtifactManager` assigns limited capacities to researchers, tracks usages, and gracefully unrolls assignments if a researcher is fired or returns all items.

## ⚙️ Technical Highlights
- Built entirely with **Raw Pointers** (`Node*`). 
- Master-level understanding of recursive balancing algorithms (`LL`, `RR`, `LR`, `RL` rotations).
- Destructor cascades ensure zero memory footprint leakage upon system `CLEAR`.

## 🚀 Getting Started
Compile this masterpiece and enter the artifact database:

```bash
# Compile all trees and logic
g++ -std=c++11 *.cpp -o ArtifactSystem

# Run
./ArtifactSystem
```
