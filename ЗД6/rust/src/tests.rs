use crate::isomorphic::are_isomorphic;

pub fn test_isomorphic(a: &str, b: &str) {
    let res = are_isomorphic(a, b);
    println!(
        "\"{}\" и \"{}\" {}.",
        a,
        b,
        if res { "изоморфны" } else { "не изоморфны" }
    );
}

pub fn run_isomorphic_tests() {
    println!("\n============================================================");
    println!(" Подзадание 6.2: Изоморфные строки (Вариант 6 - Rust)");
    println!("============================================================");

    println!("\n[Примеры из задания в PDF]:");
    test_isomorphic("fall", "redd");
    test_isomorphic("mad", "odd");
    test_isomorphic("dad", "ada");

    println!("\n[Дополнительные тесты]:");
    test_isomorphic("paper", "title");
    test_isomorphic("foo", "bar");
    test_isomorphic("ab", "aa");
    test_isomorphic("abcdef", "uvwxyz");
}
