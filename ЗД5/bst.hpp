#pragma once

#include <vector>
#include "data_structures/CompleteBinaryTree.hpp"

using namespace std;

void insertBST(CompleteBinaryTree* tree, int val);
vector<int> getLeavesAscending(const CompleteBinaryTree* tree);
vector<int> processTreeLeaves(const vector<int>& inputNumbers, CompleteBinaryTree* tree);
void printLeavesResult(const vector<int>& leaves);
