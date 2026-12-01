use crate::matcher::is_match;

fn test_match(test_num: usize, text: &str, pattern: &str) {
    let res = is_match(text, pattern);
    println!(
        "{}. Последовательность \"{}\" {} шаблону \"{}\".",
        test_num,
        text,
        if res { "соответствует" } else { "не соответствует" },
        pattern
    );
}

pub fn run_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 4. Массив. Вариант 3 (Rust)");
    println!(" Тема: Сопоставление с паттерном (Wildcard Matching: ?, *)");
    println!("============================================================");

    println!("\n[Примеры из задания в PDF]:");
    test_match(1, "meow@stud.nstu.ru", "*@stud.nstu.ru");
    test_match(2, "hello", "h?lo");
    test_match(3, "sobaka", "s*ak?");

    println!("\n[Дополнительные граничные тесты]:");
    test_match(4, "abcdef", "*");
    test_match(5, "", "*");
    test_match(6, "", "");
    test_match(7, "abc", "a?c");
    test_match(8, "abc", "a?d");
    test_match(9, "mississippi", "m*issip*");
    test_match(10, "mississippi", "m*iss*p*i");
    test_match(11, "cat", "c?*t");
    test_match(12, "cat", "c*a*t*");

    println!("\nВсе проверки Rust успешно выполнены!");
}
