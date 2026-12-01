#![allow(dead_code)]

mod doubly_linked_list;
mod interactive;
mod lru_cache;
mod lru_runner;
mod tests;

use lru_runner::{print_output, process_queries};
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
        if args.len() >= 3 {
            let cap: usize = args[1].parse().unwrap_or(2);
            let tokens: Vec<String> = args[2..].to_vec();
            let results = process_queries(cap, &tokens, false);
            print_output(&results);
            return;
        }
    }

    interactive::run_menu();
}
