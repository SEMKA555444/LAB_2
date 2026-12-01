use crate::lru_cache::LRUCache;

pub fn process_queries(capacity: usize, tokens: &[String], verbose: bool) -> Vec<i32> {
    let mut cache = LRUCache::new(capacity);
    let mut results = Vec::new();

    let mut i = 0;
    while i < tokens.len() {
        let cmd = &tokens[i];
        i += 1;
        if cmd == "SET" {
            if i + 1 < tokens.len() {
                let key: i32 = tokens[i].parse().unwrap();
                let val: i32 = tokens[i + 1].parse().unwrap();
                i += 2;
                cache.set(key, val);
                if verbose {
                    print!("  SET {} {}  -->  ", key, val);
                    cache.print_state();
                }
            }
        } else if cmd == "GET" && i < tokens.len() {
            let key: i32 = tokens[i].parse().unwrap();
            i += 1;
            let val = cache.get(key);
            results.push(val);
            if verbose {
                print!("  GET {} = {}  -->  ", key, val);
                cache.print_state();
            }
        }
    }

    results
}

pub fn print_output(results: &[i32]) {
    let strs: Vec<String> = results.iter().map(|x| x.to_string()).collect();
    println!("Вывод: {}", strs.join(" "));
}
