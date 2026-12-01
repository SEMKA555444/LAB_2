use crate::lru_cache::LRUCache;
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
    println!("\n--- Консольный ввод (Задание 7: LRU кэш, Вариант 1 - Rust) ---");
    print!("Введите емкость кэша (cap): ");
    let _ = io::stdout().flush();

    let cap_str = match read_line() {
        Some(s) if !s.is_empty() => s,
        _ => return,
    };
    let cap: usize = match cap_str.parse() {
        Ok(c) if c > 0 => c,
        _ => {
            println!("Некорректная емкость.");
            return;
        }
    };

    let mut cache = LRUCache::new(cap);
    println!("Команды: SET <key> <val>, GET <key>, PRINT, EXIT");

    loop {
        print!("lru> ");
        let _ = io::stdout().flush();
        let line = match read_line() {
            Some(l) => l,
            None => break,
        };
        if line.is_empty() {
            continue;
        }

        let tokens: Vec<&str> = line.split_whitespace().collect();
        if tokens.is_empty() {
            continue;
        }
        let first_upper = tokens[0].to_ascii_uppercase();
        if first_upper == "EXIT" || first_upper == "0" {
            break;
        }

        let mut i = 0;
        while i < tokens.len() {
            let cmd = tokens[i].to_ascii_uppercase();
            i += 1;
            if cmd == "SET" && i + 1 < tokens.len() {
                if let (Ok(k), Ok(v)) = (tokens[i].parse::<i32>(), tokens[i + 1].parse::<i32>()) {
                    i += 2;
                    cache.set(k, v);
                    cache.print_state();
                } else {
                    println!("Ошибка: ожидаются целые числа для SET.");
                    break;
                }
            } else if cmd == "GET" && i < tokens.len() {
                if let Ok(k) = tokens[i].parse::<i32>() {
                    i += 1;
                    let v = cache.get(k);
                    println!("Вывод: {}", v);
                    cache.print_state();
                } else {
                    println!("Ошибка: ожидается целое число для GET.");
                    break;
                }
            } else if cmd == "PRINT" {
                cache.print_state();
            } else {
                println!("Неизвестная или неполная команда.");
                break;
            }
        }
    }
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 7. LRU кэш (Вариант 1 - Rust)");
        println!("========================================");
        println!(" 1 - Запустить встроенные тесты");
        println!(" 2 - Ввести команды с консоли");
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
