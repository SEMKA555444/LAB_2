use crate::complete_binary_tree::{CompleteBinaryTree, TreeNode};
use std::cell::RefCell;
use std::rc::Rc;

fn insert_node(node: &mut Option<Rc<RefCell<TreeNode>>>, val: f64, size: &mut usize) {
    match node {
        None => {
            *node = Some(TreeNode::new(val));
            *size += 1;
        }
        Some(n) => {
            let data = n.borrow().data;
            if val < data {
                let mut borrowed = n.borrow_mut();
                insert_node(&mut borrowed.left, val, size);
            } else if val > data {
                let mut borrowed = n.borrow_mut();
                insert_node(&mut borrowed.right, val, size);
            }
        }
    }
}

pub fn bst_insert(tree: &mut CompleteBinaryTree, val: i32) {
    insert_node(&mut tree.root, val as f64, &mut tree.size);
}

fn collect_leaves(node: &Option<Rc<RefCell<TreeNode>>>, leaves: &mut Vec<i32>) {
    if let Some(n) = node {
        let curr = n.borrow();
        collect_leaves(&curr.left, leaves);
        if curr.left.is_none() && curr.right.is_none() {
            leaves.push(curr.data as i32);
        }
        collect_leaves(&curr.right, leaves);
    }
}

pub fn get_leaves_ascending(tree: &CompleteBinaryTree) -> Vec<i32> {
    let mut leaves = Vec::new();
    collect_leaves(&tree.root, &mut leaves);
    leaves
}

pub fn process_tree_leaves(nums: &[i32]) -> (CompleteBinaryTree, Vec<i32>) {
    let mut tree = CompleteBinaryTree::new();
    for &num in nums {
        if num == 0 {
            break;
        }
        bst_insert(&mut tree, num);
    }
    let leaves = get_leaves_ascending(&tree);
    (tree, leaves)
}
