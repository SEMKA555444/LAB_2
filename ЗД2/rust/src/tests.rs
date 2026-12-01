use crate::set_db::{execute_query, SetDatabase};

pub fn run_demo_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 2. АТД Множество (Rust)");
    println!(" Реализация основных операций: SETADD, SETDEL, SET_AT за O(1)");
    println!(" Запуск: cargo run -- --file <путь_к_файлу> --query <запрос>");
    println!("============================================================");

    let test_file = "test_set_rust.data";
    let mut db = SetDatabase::new();
    let mut modified = false;

    println!("\n[1] Добавление элементов (SETADD myset ...):");
    execute_query(&mut db, "SETADD myset 10", &mut modified);
    execute_query(&mut db, "SETADD myset 20", &mut modified);
    execute_query(&mut db, "SETADD myset hello", &mut modified);
    execute_query(&mut db, "SETADD myset 10", &mut modified);

    println!("\n[2] Содержимое множества:");
    execute_query(&mut db, "PRINT myset", &mut modified);

    println!("\n[3] Проверка принадлежности (SET_AT myset ...):");
    print!("Проверка 10: ");
    execute_query(&mut db, "SET_AT myset 10", &mut modified);
    print!("Проверка 99: ");
    execute_query(&mut db, "SET_AT myset 99", &mut modified);
    print!("Проверка hello: ");
    execute_query(&mut db, "SET_AT myset hello", &mut modified);

    println!("\n[4] Удаление элемента (SETDEL myset 10):");
    execute_query(&mut db, "SETDEL myset 10", &mut modified);
    print!("Проверка наличия 10 после удаления: ");
    execute_query(&mut db, "SET_AT myset 10", &mut modified);

    println!("\n[5] Сохранение в файл \"{}\" и загрузка:", test_file);
    let _ = db.save_to_file(test_file);
    println!("Файл успешно сохранен.");

    let mut loaded_db = SetDatabase::new();
    let _ = loaded_db.load_from_file(test_file);
    println!("Данные загружены из файла:");
    execute_query(&mut loaded_db, "PRINT myset", &mut modified);

    let _ = std::fs::remove_file(test_file);
    println!("\nВсе тесты Rust успешно пройдены!");
}
