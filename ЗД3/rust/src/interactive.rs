use crate::set_ops::{execute_query, Database3};
use crate::tests::run_demo_tests;
use std::io::{self, Write};

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim().to_string()),
    }
}

pub fn run_interactive() {
    println!("\n--- Консольный ввод (Задание 3: Множество, Вариант 3 - Rust) ---");
    println!("Доступные команды:");
    println!("  SETADD <set> <val>                - добавить элемент");
    println!("  SETDEL <set> <val>                - удалить элемент");
    println!("  SET_AT <set> <val>                - проверить наличие");
    println!("  SETUNION <A> <B> <Res>            - объединение множеств");
    println!("  SETINTERSECT <A> <B> <Res>        - пересечение множеств");
    println!("  SETDIFF <A> <B> <Res>             - разность множеств A \\ B");
    println!("  PRINT <set>                       - вывести множество");
    println!("  EXIT                              - выход в меню");

    let mut db = Database3::new();
    let mut modified = false;

    loop {
        print!("set3> ");
        let _ = io::stdout().flush();
        let line = match read_line() {
            Some(l) => l,
            None => break,
        };
        if line.is_empty() {
            continue;
        }
        let upper = line.to_ascii_uppercase();
        if upper == "EXIT" || upper == "QUIT" || upper == "0" {
            break;
        }
        execute_query(&mut db, &line, &mut modified);
    }
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 3. Множество (Вариант 3 - Rust)");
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
            "1" => run_demo_tests(),
            "2" => run_interactive(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
