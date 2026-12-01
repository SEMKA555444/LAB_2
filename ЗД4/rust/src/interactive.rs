use crate::matcher::is_match;
use crate::tests::run_tests;
use std::io::{self, Write};

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim_end_matches(&['\r', '\n'][..]).to_string()),
    }
}

pub fn run_interactive() {
    println!("\n--- Консольный ввод (Задание 4: Массив, Вариант 3 - Rust) ---");
    println!("Введите строку и шаблон с '?' и '*' (для выхода введите /exit)");

    loop {
        print!("Строка> ");
        let _ = io::stdout().flush();
        let text = match read_line() {
            Some(t) => t,
            None => break,
        };
        if text == "/exit" {
            break;
        }

        print!("Шаблон> ");
        let _ = io::stdout().flush();
        let pattern = match read_line() {
            Some(p) => p,
            None => break,
        };
        if pattern == "/exit" {
            break;
        }

        let res = is_match(&text, &pattern);
        println!(
            "Последовательность \"{}\" {} шаблону \"{}\".",
            text,
            if res { "соответствует" } else { "не соответствует" },
            pattern
        );
    }
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 4. Массив (Вариант 3 - Rust)");
        println!("========================================");
        println!(" 1 - Запустить встроенные тесты");
        println!(" 2 - Ввести данные с консоли");
        println!(" 0 - Выход");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let choice = match read_line() {
            Some(c) => c.trim().to_string(),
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
