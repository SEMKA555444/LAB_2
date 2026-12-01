use crate::set_ops::{execute_query, Database3};

pub fn run_demo_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 3. Множество. Вариант 3 (Rust)");
    println!(" Тема: Дополнительные операции Множества (Объединение, Пересечение, Разность)");
    println!("============================================================");

    let mut db = Database3::new();
    let mut modified = false;

    execute_query(&mut db, "SETADD A 1", &mut modified);
    execute_query(&mut db, "SETADD A 2", &mut modified);
    execute_query(&mut db, "SETADD A 3", &mut modified);
    execute_query(&mut db, "SETADD A 4", &mut modified);
    execute_query(&mut db, "SETADD A 5", &mut modified);

    execute_query(&mut db, "SETADD B 4", &mut modified);
    execute_query(&mut db, "SETADD B 5", &mut modified);
    execute_query(&mut db, "SETADD B 6", &mut modified);
    execute_query(&mut db, "SETADD B 7", &mut modified);
    execute_query(&mut db, "SETADD B 8", &mut modified);

    println!("\n[Исходные множества]:");
    execute_query(&mut db, "PRINT A", &mut modified);
    execute_query(&mut db, "PRINT B", &mut modified);

    println!("\n[1] Объединение множеств (SETUNION A B UnionAB):");
    execute_query(&mut db, "SETUNION A B UnionAB", &mut modified);

    println!("\n[2] Пересечение множеств (SETINTERSECT A B IntersectAB):");
    execute_query(&mut db, "SETINTERSECT A B IntersectAB", &mut modified);

    println!("\n[3] Разность множеств A \\ B (SETDIFF A B DiffAB):");
    execute_query(&mut db, "SETDIFF A B DiffAB", &mut modified);

    println!("\n[4] Разность множеств B \\ A (SETDIFF B A DiffBA):");
    execute_query(&mut db, "SETDIFF B A DiffBA", &mut modified);

    println!("\n[5] Проверка работы с непересекающимися множествами:");
    execute_query(&mut db, "SETADD C x", &mut modified);
    execute_query(&mut db, "SETADD C y", &mut modified);
    execute_query(&mut db, "SETINTERSECT A C IntersectAC", &mut modified);
    execute_query(&mut db, "SETDIFF A C DiffAC", &mut modified);

    println!("\nВсе операции Rust успешно протестированы!");
}
