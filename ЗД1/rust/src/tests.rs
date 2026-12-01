use crate::scheduler::{check_task_schedule, print_result};

fn run_case(title: &str, desc: &str, tasks: &[&str], deps: &[(&str, &str)]) {
    println!("\n[{}]", title);
    println!("Ввод: {}", desc);
    let t: Vec<String> = tasks.iter().map(|s| s.to_string()).collect();
    let d: Vec<(String, String)> = deps
        .iter()
        .map(|(a, b)| (a.to_string(), b.to_string()))
        .collect();
    let res = check_task_schedule(&t, &d);
    print_result(&res);
}

pub fn run_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 1 (Стек). Вариант 5 (Rust)");
    println!(" Тема: Проверка порядка выполнения задач");
    println!("============================================================");

    run_case(
        "Тест 1 - Пример 1 из задания",
        "задачи = ['A', 'B', 'C'], зависимости = [('A', 'B'), ('B','C')]",
        &["A", "B", "C"],
        &[("A", "B"), ("B", "C")],
    );

    run_case(
        "Тест 2 - Пример 2 из задания",
        "задачи = ['A', 'B', 'C', 'D'], зависимости = [('A', 'B'), ('A', 'D'), ('B','C'), ('C','A')]",
        &["A", "B", "C", "D"],
        &[("A", "B"), ("A", "D"), ("B", "C"), ("C", "A")],
    );

    run_case(
        "Тест 3 - Независимые задачи",
        "задачи = ['X', 'Y', 'Z'], зависимости = []",
        &["X", "Y", "Z"],
        &[],
    );

    run_case(
        "Тест 4 - Разветвленный граф зависимостей",
        "сборка и развертывание проекта",
        &["Init", "Build", "Lint", "Test", "Deploy"],
        &[
            ("Build", "Init"),
            ("Lint", "Init"),
            ("Test", "Build"),
            ("Test", "Lint"),
            ("Deploy", "Test"),
        ],
    );

    run_case(
        "Тест 5 - Взаимная блокировка двух задач",
        "Task1 зависит от Task2, Task2 зависит от Task1",
        &["Task1", "Task2"],
        &[("Task1", "Task2"), ("Task2", "Task1")],
    );
}
