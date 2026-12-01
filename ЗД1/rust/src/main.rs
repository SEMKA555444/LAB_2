#![allow(dead_code)]

mod interactive;
mod scheduler;
mod stack;
mod tests;

use std::env;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        let arg = args[1].as_str();
        if arg == "--help" || arg == "-h" {
            println!("Использование:");
            println!("  cargo run                  # Интерактивное меню");
            println!("  cargo run -- --test        # Запуск встроенных тестов");
            println!("  cargo run -- --interactive # Консольный ввод");
            return;
        }
        if arg == "--test" || arg == "-t" {
            tests::run_tests();
            return;
        }
        if arg == "--interactive" || arg == "-i" {
            interactive::run_interactive();
            return;
        }
    }

    interactive::run_menu();
}
