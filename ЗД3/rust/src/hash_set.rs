#![allow(dead_code)]

use std::collections::hash_map::DefaultHasher;
use std::hash::{Hash, Hasher};

use crate::one_linked_list::OneLinkedList;

#[derive(Debug, Clone)]
pub struct HashSet<T: Hash + Eq + Clone> {
    buckets: Vec<OneLinkedList<T>>,
    count: usize,
}

impl<T: Hash + Eq + Clone> Default for HashSet<T> {
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Hash + Eq + Clone> HashSet<T> {
    pub fn new() -> Self {
        Self::with_capacity(16)
    }

    pub fn with_capacity(cap: usize) -> Self {
        let actual_cap = if cap < 8 { 8 } else { cap };
        let mut buckets = Vec::with_capacity(actual_cap);
        for _ in 0..actual_cap {
            buckets.push(OneLinkedList::new());
        }
        Self { buckets, count: 0 }
    }

    fn hash_index(val: &T, num_buckets: usize) -> usize {
        let mut hasher = DefaultHasher::new();
        val.hash(&mut hasher);
        (hasher.finish() as usize) % num_buckets
    }

    fn rehash(&mut self, new_cap: usize) {
        let mut new_buckets = Vec::with_capacity(new_cap);
        for _ in 0..new_cap {
            new_buckets.push(OneLinkedList::new());
        }

        for bucket in &mut self.buckets {
            while let Some(val) = bucket.pop_front() {
                let idx = Self::hash_index(&val, new_cap);
                new_buckets[idx].push_back(val);
            }
        }
        self.buckets = new_buckets;
    }

    pub fn add(&mut self, val: T) -> bool {
        if self.contains(&val) {
            return false;
        }
        if (self.count + 1) * 4 > self.buckets.len() * 3 {
            self.rehash(self.buckets.len() * 2);
        }
        let idx = Self::hash_index(&val, self.buckets.len());
        self.buckets[idx].push_back(val);
        self.count += 1;
        true
    }

    pub fn remove(&mut self, val: &T) -> bool {
        if !self.contains(val) {
            return false;
        }
        let idx = Self::hash_index(val, self.buckets.len());
        self.buckets[idx].delete_by_value(val);
        self.count -= 1;
        true
    }

    pub fn contains(&self, val: &T) -> bool {
        if self.count == 0 {
            return false;
        }
        let idx = Self::hash_index(val, self.buckets.len());
        self.buckets[idx].search_by_value(val).is_some()
    }

    pub fn size(&self) -> usize {
        self.count
    }

    pub fn is_empty(&self) -> bool {
        self.count == 0
    }

    pub fn get_elements(&self) -> Vec<T> {
        let mut res = Vec::with_capacity(self.count);
        for bucket in &self.buckets {
            res.extend(bucket.to_vec());
        }
        res
    }
}
