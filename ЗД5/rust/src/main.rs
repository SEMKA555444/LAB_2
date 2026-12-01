#![allow(dead_code)]

mod bst;
mod complete_binary_tree;
mod interactive;
mod tests;

use bst::process_tree_leaves;
use std::env;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        let arg = args[1].as_str();
        if arg == "--test" || arg == "-t" {
            tests::run_tests();
            return;
        }
        if arg == "--interactive" || arg == "-i" {
            interactive::run_interactive();
            return;
        }
        let mut nums = Vec::new();
        for arg in &args[1..] {
            if let Ok(val) = arg.parse::<i32>() {
                nums.push(val);
                if val == 0 {
                    break;
                }
            }
        }
        if !nums.is_empty() {
            let (_, leaves) = process_tree_leaves(&nums);
            let leaves_str: Vec<String> = leaves.iter().map(|x| x.to_string()).collect();
            println!("Вывод: {}", leaves_str.join(" "));
            return;
        }
    }

    interactive::run_menu();
}
