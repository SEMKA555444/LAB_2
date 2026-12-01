#![allow(dead_code)]

use crate::array::Array;
use std::collections::hash_map::DefaultHasher;
use std::hash::{Hash, Hasher};

#[derive(Debug, Clone, PartialEq)]
pub enum SlotState {
    Empty,
    Occupied,
    Deleted,
}

#[derive(Debug, Clone)]
pub struct HashEntry<K, V> {
    pub key: Option<K>,
    pub value: Option<V>,
    pub state: SlotState,
}

impl<K, V> Default for HashEntry<K, V> {
    fn default() -> Self {
        Self {
            key: None,
            value: None,
            state: SlotState::Empty,
        }
    }
}

pub struct HashTable<K: Hash + Eq + Clone, V: Clone> {
    slots: Array<HashEntry<K, V>>,
    capacity: usize,
    size: usize,
    use_double_hashing: bool,
    pub total_insert_probes: usize,
    pub total_find_probes: usize,
}

impl<K: Hash + Eq + Clone, V: Clone> HashTable<K, V> {
    pub fn new(capacity: usize, use_double_hashing: bool) -> Self {
        let cap = if capacity > 2 { capacity } else { 101 };
        let mut slots = Array::new();
        for _ in 0..cap {
            slots.push_back(HashEntry::default());
        }
        Self {
            slots,
            capacity: cap,
            size: 0,
            use_double_hashing,
            total_insert_probes: 0,
            total_find_probes: 0,
        }
    }

    fn hash1(&self, key: &K) -> usize {
        let mut hasher = DefaultHasher::new();
        key.hash(&mut hasher);
        (hasher.finish() as usize) % self.capacity
    }

    fn step(&self, key: &K) -> usize {
        if !self.use_double_hashing {
            return 1;
        }
        let mut hasher = DefaultHasher::new();
        key.hash(&mut hasher);
        hasher.write_u8(0xAA);
        ((hasher.finish() as usize) % (self.capacity - 1)) + 1
    }

    pub fn insert(&mut self, key: K, value: V) -> bool {
        if self.size >= self.capacity {
            return false;
        }
        let h1 = self.hash1(&key);
        let step = self.step(&key);
        let mut first_deleted = None;
        let mut probes = 0;

        for i in 0..self.capacity {
            probes += 1;
            let idx = (h1 + i * step) % self.capacity;
            let entry = &mut self.slots.data[idx];
            match entry.state {
                SlotState::Occupied => {
                    if entry.key.as_ref() == Some(&key) {
                        entry.value = Some(value);
                        self.total_insert_probes += probes;
                        return true;
                    }
                }
                SlotState::Deleted => {
                    if first_deleted.is_none() {
                        first_deleted = Some(idx);
                    }
                }
                SlotState::Empty => {
                    let target = first_deleted.unwrap_or(idx);
                    self.slots.data[target].key = Some(key);
                    self.slots.data[target].value = Some(value);
                    self.slots.data[target].state = SlotState::Occupied;
                    self.size += 1;
                    self.total_insert_probes += probes;
                    return true;
                }
            }
        }

        if let Some(target) = first_deleted {
            self.slots.data[target].key = Some(key);
            self.slots.data[target].value = Some(value);
            self.slots.data[target].state = SlotState::Occupied;
            self.size += 1;
            self.total_insert_probes += probes;
            return true;
        }
        false
    }

    pub fn find(&mut self, key: &K) -> Option<V> {
        let h1 = self.hash1(key);
        let step = self.step(key);
        let mut probes = 0;

        for i in 0..self.capacity {
            probes += 1;
            let idx = (h1 + i * step) % self.capacity;
            let entry = &self.slots.data[idx];
            match entry.state {
                SlotState::Empty => {
                    self.total_find_probes += probes;
                    return None;
                }
                SlotState::Occupied => {
                    if entry.key.as_ref() == Some(key) {
                        let res = entry.value.clone();
                        self.total_find_probes += probes;
                        return res;
                    }
                }
                SlotState::Deleted => {}
            }
        }
        self.total_find_probes += probes;
        None
    }

    pub fn contains(&mut self, key: &K) -> bool {
        self.find(key).is_some()
    }

    pub fn remove(&mut self, key: &K) -> bool {
        let h1 = self.hash1(key);
        let step = self.step(key);
        for i in 0..self.capacity {
            let idx = (h1 + i * step) % self.capacity;
            match self.slots.data[idx].state {
                SlotState::Empty => return false,
                SlotState::Occupied => {
                    if self.slots.data[idx].key.as_ref() == Some(key) {
                        self.slots.data[idx].state = SlotState::Deleted;
                        self.size -= 1;
                        return true;
                    }
                }
                SlotState::Deleted => {}
            }
        }
        false
    }
}
