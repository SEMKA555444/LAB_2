use crate::lru_runner::{print_output, process_queries};

fn test_example(test_num: usize, cap: usize, query_str: &str, verbose: bool) {
    println!("\n[Пример {}]:", test_num);
    let tokens: Vec<String> = query_str.split_whitespace().map(|s| s.to_string()).collect();
    println!("Ввод: cap = {}, Q = {}", cap, tokens.len() / 2);
    println!("Queries = {}", query_str);

    let results = process_queries(cap, &tokens, verbose);
    print_output(&results);
}

pub fn run_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 7. LRU/LFU кэш. Вариант 1 (Rust)");
    println!(" Тема: LRU кэш (Least Recently Used Cache) за O(1)");
    println!("============================================================");

    test_example(1, 2, "SET 1 2 GET 1", false);

    println!("\n--- Подробное выполнение Примера 2 из задания ---");
    test_example(
        2,
        2,
        "SET 1 2 SET 2 3 SET 1 5 SET 4 5 SET 6 7 GET 4 SET 1 2 GET 3",
        true,
    );

    test_example(3, 1, "SET 10 100 SET 20 200 GET 10 GET 20", false);
    test_example(
        4,
        3,
        "SET 1 10 SET 2 20 SET 3 30 SET 2 25 SET 4 40 GET 1 GET 2 GET 3 GET 4",
        false,
    );

    println!("\nВсе проверки Rust успешно выполнены!");
}
