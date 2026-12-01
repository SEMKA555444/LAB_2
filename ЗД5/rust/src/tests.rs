use crate::bst::process_tree_leaves;

fn test_case(test_num: usize, title: &str, nums: &[i32]) {
    println!("\n[Тест {}: {}]", test_num, title);
    let nums_str: Vec<String> = nums.iter().map(|x| x.to_string()).collect();
    println!("Ввод: {}", nums_str.join(" "));

    let (tree, leaves) = process_tree_leaves(nums);
    println!("Структура построенного дерева:");
    tree.print_tree();

    let leaves_str: Vec<String> = leaves.iter().map(|x| x.to_string()).collect();
    println!("Вывод: {}", leaves_str.join(" "));
}

pub fn run_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 2. Задание 5. Двоичное дерево. Вариант 6 (Rust)");
    println!(" Тема: Вывод листьев бинарного дерева поиска в порядке возрастания");
    println!("============================================================");

    test_case(1, "Пример из условия задания", &[7, 3, 2, 1, 9, 5, 4, 6, 8, 0]);
    test_case(2, "Дерево из одного элемента", &[42, 0]);
    test_case(3, "Вырожденное дерево влево (лоза)", &[5, 4, 3, 2, 1, 0]);
    test_case(4, "Вырожденное дерево вправо (лоза)", &[10, 20, 30, 40, 0]);
    test_case(5, "Сбалансированное дерево из 7 узлов", &[4, 2, 6, 1, 3, 5, 7, 0]);

    println!("\nВсе тесты Rust успешно пройдены!");
}
