#![allow(dead_code)]

mod array;
mod interactive;
mod matcher;
mod tests;

use matcher::is_match;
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
            let res = is_match(&args[1], &args[2]);
            println!(
                "Последовательность \"{}\" {} шаблону \"{}\".",
                args[1],
                if res { "соответствует" } else { "не соответствует" },
                args[2]
            );
            return;
        }
    }

    interactive::run_menu();
}
