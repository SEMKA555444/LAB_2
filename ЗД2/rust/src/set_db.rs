use crate::hash_set::HashSet;
use std::collections::HashMap;
use std::fs::{File, OpenOptions};
use std::io::{BufRead, BufReader, Write};

pub struct SetDatabase {
    pub sets: HashMap<String, HashSet<String>>,
}

impl SetDatabase {
    pub fn new() -> Self {
        Self {
            sets: HashMap::new(),
        }
    }

    pub fn get_or_create(&mut self, name: &str) -> &mut HashSet<String> {
        self.sets
            .entry(name.to_string())
            .or_insert_with(HashSet::new)
    }

    pub fn get(&self, name: &str) -> Option<&HashSet<String>> {
        self.sets.get(name)
    }

    pub fn get_mut(&mut self, name: &str) -> Option<&mut HashSet<String>> {
        self.sets.get_mut(name)
    }

    pub fn load_from_file(&mut self, filename: &str) -> std::io::Result<()> {
        self.sets.clear();
        let file = match File::open(filename) {
            Ok(f) => f,
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => return Ok(()),
            Err(e) => return Err(e),
        };

        let reader = BufReader::new(file);
        for line in reader.lines() {
            let line = line?;
            let trimmed = line.trim();
            if trimmed.is_empty() || trimmed.starts_with('#') {
                continue;
            }
            let tokens = tokenize(trimmed);
            if tokens.len() < 2 {
                continue;
            }
            if tokens[0].eq_ignore_ascii_case("SET") {
                let set = self.get_or_create(&tokens[1]);
                for elem in &tokens[2..] {
                    set.add(elem.clone());
                }
            }
        }
        Ok(())
    }

    pub fn save_to_file(&self, filename: &str) -> std::io::Result<()> {
        let mut file = OpenOptions::new()
            .write(true)
            .create(true)
            .truncate(true)
            .open(filename)?;

        for (name, set) in &self.sets {
            let mut line = format!("SET {}", name);
            for elem in set.get_elements() {
                line.push(' ');
                line.push_str(&elem);
            }
            line.push('\n');
            file.write_all(line.as_bytes())?;
        }
        Ok(())
    }
}

pub fn tokenize(s: &str) -> Vec<String> {
    let mut tokens = Vec::new();
    let mut current = String::new();
    let mut in_quotes = false;
    let mut quote_char = '\0';

    let mut chars = s.chars();
    while let Some(c) = chars.next() {
        if in_quotes {
            if c == '\\' {
                if let Some(next_c) = chars.next() {
                    current.push(next_c);
                }
            } else if c == quote_char {
                in_quotes = false;
            } else {
                current.push(c);
            }
        } else if c.is_whitespace() {
            if !current.is_empty() {
                tokens.push(current.clone());
                current.clear();
            }
        } else if c == '"' || c == '\'' {
            in_quotes = true;
            quote_char = c;
        } else {
            current.push(c);
        }
    }
    if !current.is_empty() {
        tokens.push(current);
    }
    tokens
}

pub fn execute_query(db: &mut SetDatabase, query_str: &str, modified: &mut bool) -> bool {
    *modified = false;
    let tokens = tokenize(query_str);
    if tokens.is_empty() {
        return true;
    }

    let cmd = tokens[0].to_ascii_uppercase();
    match cmd.as_str() {
        "SETADD" => {
            if tokens.len() < 3 {
                eprintln!("Ошибка: использование SETADD <set_name> <value>");
                return false;
            }
            let set_name = &tokens[1];
            let val = tokens[2].clone();
            let set = db.get_or_create(set_name);
            if set.add(val.clone()) {
                *modified = true;
                println!("OK (элемент \"{}\" добавлен в множество {})", val, set_name);
            } else {
                println!(
                    "EXISTS (элемент \"{}\" уже присутствует в множестве {})",
                    val, set_name
                );
            }
            true
        }
        "SETDEL" => {
            if tokens.len() < 3 {
                eprintln!("Ошибка: использование SETDEL <set_name> <value>");
                return false;
            }
            let set_name = &tokens[1];
            let val = &tokens[2];
            if let Some(set) = db.get_mut(set_name) {
                if set.remove(val) {
                    *modified = true;
                    println!("OK (элемент \"{}\" удален из множества {})", val, set_name);
                } else {
                    println!(
                        "NOT_FOUND (элемент \"{}\" отсутствует в множестве {})",
                        val, set_name
                    );
                }
            } else {
                println!("NOT_FOUND (множество {} не существует)", set_name);
            }
            true
        }
        "SET_AT" => {
            if tokens.len() < 3 {
                eprintln!("Ошибка: использование SET_AT <set_name> <value>");
                return false;
            }
            let exists = db.get(&tokens[1]).map_or(false, |s| s.contains(&tokens[2]));
            println!("{}", if exists { "true" } else { "false" });
            true
        }
        "SETPRINT" | "PRINT" => {
            if tokens.len() < 2 {
                eprintln!("Ошибка: использование PRINT <set_name>");
                return false;
            }
            if let Some(set) = db.get(&tokens[1]) {
                println!("{} = {{ {} }}", tokens[1], set.get_elements().join(", "));
            } else {
                println!("Множество {} пусто или не существует.", tokens[1]);
            }
            true
        }
        _ => {
            eprintln!("Неизвестная команда: {}", cmd);
            false
        }
    }
}
