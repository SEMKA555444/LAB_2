#include "bst.hpp"
#include <iostream>

using namespace std;

static void insertNodeBST(TreeNode*& node, double val, int& treeSize) {
    if (!node) {
        node = new TreeNode{val, nullptr, nullptr};
        treeSize++;
        return;
    }
    if (val < node->data) {
        insertNodeBST(node->left, val, treeSize);
    } else if (val > node->data) {
        insertNodeBST(node->right, val, treeSize);
    }
}

void insertBST(CompleteBinaryTree* tree, int val) {
    if (!tree) return;
    insertNodeBST(tree->root, static_cast<double>(val), tree->size);
}

static void collectLeavesInOrder(TreeNode* node, vector<int>& leaves) {
    if (!node) return;
    collectLeavesInOrder(node->left, leaves);
    if (node->left == nullptr && node->right == nullptr) {
        leaves.push_back(static_cast<int>(node->data));
    }
    collectLeavesInOrder(node->right, leaves);
}

vector<int> getLeavesAscending(const CompleteBinaryTree* tree) {
    vector<int> leaves;
    if (tree) {
        collectLeavesInOrder(tree->root, leaves);
    }
    return leaves;
}

vector<int> processTreeLeaves(const vector<int>& inputNumbers, CompleteBinaryTree* tree) {
    for (int num : inputNumbers) {
        if (num == 0) break;
        insertBST(tree, num);
    }
    return getLeavesAscending(tree);
}

void printLeavesResult(const vector<int>& leaves) {
    cout << "Вывод:";
    for (int leaf : leaves) {
        cout << " " << leaf;
    }
    cout << endl;
}
