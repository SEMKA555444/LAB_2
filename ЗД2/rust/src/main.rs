#![allow(dead_code)]

mod array;
mod hash_set;
mod interactive;
mod one_linked_list;
mod set_db;
mod tests;

use set_db::{execute_query, SetDatabase};
use std::env;

fn main() {
    let args: Vec<String> = env::args().collect();
    let mut filename = None;
    let mut query = None;

    let mut i = 1;
    while i < args.len() {
        if args[i] == "--test" || args[i] == "-t" {
            tests::run_demo_tests();
            return;
        }
        if args[i] == "--interactive" || args[i] == "-i" {
            interactive::run_interactive();
            return;
        }
        if args[i] == "--file" && i + 1 < args.len() {
            filename = Some(args[i + 1].clone());
            i += 2;
        } else if args[i] == "--query" && i + 1 < args.len() {
            query = Some(args[i + 1].clone());
            i += 2;
        } else {
            i += 1;
        }
    }

    if let (Some(f), Some(q)) = (filename, query) {
        let mut db = SetDatabase::new();
        let _ = db.load_from_file(&f);
        let mut modified = false;
        let ok = execute_query(&mut db, &q, &mut modified);
        if ok && modified {
            let _ = db.save_to_file(&f);
        }
        if !ok {
            std::process::exit(1);
        }
        return;
    }

    interactive::run_menu();
}
