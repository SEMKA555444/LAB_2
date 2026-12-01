use crate::scheduler::{check_task_schedule, print_result};
use crate::tests::run_tests;
use std::io::{self, Write};

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim().to_string()),
    }
}

pub fn run_interactive() {
    println!("\n--- Консольный ввод (Задание 1: Стек, Вариант 5 - Rust) ---");
    print!("Введите задачи через пробел (например: A B C): ");
    let _ = io::stdout().flush();

    let line = match read_line() {
        Some(l) if !l.is_empty() => l,
        _ => return,
    };

    let tasks: Vec<String> = line.split_whitespace().map(|s| s.to_string()).collect();
    let mut deps: Vec<(String, String)> = Vec::new();

    println!("Введите зависимости в формате <Задача> <От_кого_зависит> (пустая строка - завершить):");
    loop {
        print!("dep> ");
        let _ = io::stdout().flush();
        match read_line() {
            Some(d) if !d.is_empty() => {
                let parts: Vec<&str> = d.split_whitespace().collect();
                if parts.len() >= 2 {
                    deps.push((parts[0].to_string(), parts[1].to_string()));
                } else {
                    println!("Ожидается пара задач через пробел.");
                }
            }
            _ => break,
        }
    }

    let res = check_task_schedule(&tasks, &deps);
    print_result(&res);
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 1. Стек (Вариант 5 - Rust)");
        println!("========================================");
        println!(" 1 - Запустить встроенные тесты");
        println!(" 2 - Ввести данные с консоли");
        println!(" 0 - Выход");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let choice = match read_line() {
            Some(c) => c,
            None => break,
        };

        match choice.as_str() {
            "1" => run_tests(),
            "2" => run_interactive(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
