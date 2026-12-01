#![allow(dead_code)]

mod analysis;
mod array;
mod hash_table;
mod interactive;
mod isomorphic;
mod tests;

use std::env;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        let arg = args[1].as_str();
        if arg == "--test" || arg == "-t" {
            analysis::run_empirical_analysis();
            tests::run_isomorphic_tests();
            return;
        }
        if arg == "--interactive" || arg == "-i" {
            interactive::run_interactive();
            return;
        }
        if args.len() >= 3 {
            tests::test_isomorphic(&args[1], &args[2]);
            return;
        }
    }

    interactive::run_menu();
}
