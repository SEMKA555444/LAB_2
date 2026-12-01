use crate::bst::process_tree_leaves;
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
    println!("\n--- Консольный ввод (Задание 5: Двоичное дерево, Вариант 6 - Rust) ---");
    println!("Введите целые числа через пробел, оканчивающиеся 0 (например: 7 3 2 1 9 5 4 6 8 0):");
    print!("> ");
    let _ = io::stdout().flush();

    let mut nums = Vec::new();
    let mut got_zero = false;

    while !got_zero {
        let line = match read_line() {
            Some(l) => l,
            None => break,
        };
        if nums.is_empty() && line.is_empty() {
            break;
        }
        for tok in line.split_whitespace() {
            if let Ok(val) = tok.parse::<i32>() {
                nums.push(val);
                if val == 0 {
                    got_zero = true;
                    break;
                }
            }
        }
        if !got_zero {
            print!("> ");
            let _ = io::stdout().flush();
        }
    }

    if nums.is_empty() || (nums.len() == 1 && nums[0] == 0) {
        println!("Последовательность пуста.");
        return;
    }

    let (tree, leaves) = process_tree_leaves(&nums);
    println!("Структура построенного дерева:");
    tree.print_tree();

    let leaves_str: Vec<String> = leaves.iter().map(|x| x.to_string()).collect();
    println!("Вывод: {}", leaves_str.join(" "));
}

pub fn run_menu() {
    loop {
        println!("\n========================================");
        println!(" Задание 5. Двоичное дерево (Вариант 6 - Rust)");
        println!("========================================");
        println!(" 1 - Запустить встроенные тесты");
        println!(" 2 - Ввести числа с консоли");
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
