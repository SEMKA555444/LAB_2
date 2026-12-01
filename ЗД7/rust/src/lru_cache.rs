#![allow(dead_code)]

use crate::doubly_linked_list::DoublyLinkedList;
use std::collections::HashMap;

pub struct LRUCache {
    capacity: usize,
    list: DoublyLinkedList<(i32, i32)>,
    map: HashMap<i32, usize>,
}

impl LRUCache {
    pub fn new(capacity: usize) -> Self {
        let cap = if capacity > 0 { capacity } else { 1 };
        Self {
            capacity: cap,
            list: DoublyLinkedList::new(),
            map: HashMap::with_capacity(cap),
        }
    }

    pub fn get(&mut self, key: i32) -> i32 {
        if let Some(&idx) = self.map.get(&key) {
            let val = self.list.get_by_idx_mut(idx).unwrap().1;
            self.list.move_to_front_idx(idx);
            val
        } else {
            -1
        }
    }

    pub fn set(&mut self, key: i32, value: i32) {
        if let Some(&idx) = self.map.get(&key) {
            self.list.get_by_idx_mut(idx).unwrap().1 = value;
            self.list.move_to_front_idx(idx);
            return;
        }

        if self.list.len() >= self.capacity {
            if let Some((lru_key, _)) = self.list.pop_back() {
                self.map.remove(&lru_key);
            }
        }

        let new_idx = self.list.push_front_idx((key, value));
        self.map.insert(key, new_idx);
    }

    pub fn print_state(&self) {
        print!("Состояние кэша (от свежих к старым): [ ");
        for (k, v) in self.list.to_vec() {
            print!("({} -> {}) ", k, v);
        }
        println!("]");
    }
}
