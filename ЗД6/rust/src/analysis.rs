use crate::hash_table::HashTable;

fn next_pseudo_random(seed: &mut u32) -> usize {
    *seed = seed.wrapping_mul(1664525).wrapping_add(1013904223);
    ((*seed >> 1) % 1_000_000 + 1) as usize
}

pub fn run_empirical_analysis() {
    println!("============================================================");
    println!(" Подзадание 6.1: Эмпирический анализ разрешения коллизий (Rust)");
    println!(" Методы: Линейное апробирование (LP) vs Двойное хеширование (DH)");
    println!("============================================================");

    let table_size = 1009usize;
    let target_alphas = [0.25, 0.50, 0.75, 0.90];
    let mut seed = 42u32;

    println!(
        "{:<16} {:<16} {:<22} {:<22} {:<20} {:<20}",
        "Коэфф. (alpha)",
        "Элементов (N)",
        "LP Ср. проб (Вставка)",
        "DH Ср. проб (Вставка)",
        "LP Ср. проб (Поиск)",
        "DH Ср. проб (Поиск)"
    );
    println!("{}", "-".repeat(116));

    for &alpha in &target_alphas {
        let n = (table_size as f64 * alpha) as usize;
        let mut lp = HashTable::new(table_size, false);
        let mut dh = HashTable::new(table_size, true);
        let mut keys = Vec::with_capacity(n);

        while keys.len() < n {
            let key = next_pseudo_random(&mut seed);
            if !lp.contains(&key) {
                lp.insert(key, key * 2);
                dh.insert(key, key * 2);
                keys.push(key);
            }
        }

        let lp_avg_insert = lp.total_insert_probes as f64 / n as f64;
        let dh_avg_insert = dh.total_insert_probes as f64 / n as f64;

        lp.total_find_probes = 0;
        dh.total_find_probes = 0;

        for k in &keys {
            lp.find(k);
            dh.find(k);
        }

        let lp_avg_find = lp.total_find_probes as f64 / n as f64;
        let dh_avg_find = dh.total_find_probes as f64 / n as f64;

        println!(
            "{:<16.2} {:<16} {:<22.3} {:<22.3} {:<20.3} {:<20.3}",
            alpha, n, lp_avg_insert, dh_avg_insert, lp_avg_find, dh_avg_find
        );
    }
}
