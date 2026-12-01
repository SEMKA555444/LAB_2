use crate::analysis::run_empirical_analysis;
use crate::hash_table::HashTable;
use crate::tests::{run_isomorphic_tests, test_isomorphic};
use std::io::{self, Write};

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim_end_matches(&['\r', '\n'][..]).to_string()),
    }
}

fn run_isomorphic_interactive() {
    print!("Введите первую строку: ");
    let _ = io::stdout().flush();
    let a = match read_line() {
        Some(s) => s,
        None => return,
    };

    print!("Введите вторую строку: ");
    let _ = io::stdout().flush();
    let b = match read_line() {
        Some(s) => s,
        None => return,
    };

    test_isomorphic(&a, &b);
}

fn run_hash_table_interactive() {
    print!("Выберите метод разрешения коллизий (1 - Линейное апробирование, 2 - Двойное хеширование): ");
    let _ = io::stdout().flush();
    let mode = match read_line() {
        Some(m) => m,
        None => return,
    };
    let use_double = mode.trim() == "2";

    let mut ht: HashTable<String, String> = HashTable::new(101, use_double);
    println!("Команды: INSERT <key> <val>, FIND <key>, DEL <key>, EXIT");

    loop {
        print!("ht> ");
        let _ = io::stdout().flush();
        let line = match read_line() {
            Some(l) => l,
            None => break,
        };
        let parts: Vec<&str> = line.split_whitespace().collect();
        if parts.is_empty() {
            continue;
        }
        let cmd = parts[0].to_ascii_uppercase();
        if cmd == "EXIT" || cmd == "0" {
            break;
        }

        match cmd.as_str() {
            "INSERT" if parts.len() >= 3 => {
                let ok = ht.insert(parts[1].to_string(), parts[2].to_string());
                println!("{}", if ok { "OK" } else { "FULL" });
            }
            "FIND" if parts.len() >= 2 => {
                match ht.find(&parts[1].to_string()) {
                    Some(v) => println!("Найдено: {}", v),
                    None => println!("Не найдено"),
                }
            }
            "DEL" if parts.len() >= 2 => {
                let ok = ht.remove(&parts[1].to_string());
                println!("{}", if ok { "Удалено" } else { "Не найдено" });
            }
            _ => println!("Неизвестная или неполная команда."),
        }
    }
}

pub fn run_interactive() {
    loop {
        println!("\n--- Консольный ввод (Задание 6: Хеш-таблица - Rust) ---");
        println!(" 1 - Проверить две строки на изоморфность (6.2)");
        println!(" 2 - Работа с хеш-таблицей (LP / DH) (6.1)");
        println!(" 0 - Назад");
        print!("Выберите пункт: ");
        let _ = io::stdout().flush();

        let choice = match read_line() {
            Some(c) => c.trim().to_string(),
            None => break,
        };

        match choice.as_str() {
            "1" => run_isomorphic_interactive(),
            "2" => run_hash_table_interactive(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 6. Хеш-таблица (6.1: 1, 6.2: 6 - Rust)");
        println!("========================================");
        println!(" 1 - Запустить анализ и тесты");
        println!(" 2 - Ввести данные с консоли");
        println!(" 0 - Выход");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let choice = match read_line() {
            Some(c) => c.trim().to_string(),
            None => break,
        };

        match choice.as_str() {
            "1" => {
                run_empirical_analysis();
                run_isomorphic_tests();
            }
            "2" => run_interactive(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
