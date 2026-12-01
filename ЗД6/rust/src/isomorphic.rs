use crate::hash_table::HashTable;

pub fn are_isomorphic(a: &str, b: &str) -> bool {
    let a_chars: Vec<char> = a.chars().collect();
    let b_chars: Vec<char> = b.chars().collect();

    if a_chars.len() != b_chars.len() {
        return false;
    }

    let mut map_ab = HashTable::new(127, true);
    let mut map_ba = HashTable::new(127, true);

    for i in 0..a_chars.len() {
        let ca = a_chars[i];
        let cb = b_chars[i];

        if let Some(mapped_b) = map_ab.find(&ca) {
            if mapped_b != cb {
                return false;
            }
        } else {
            map_ab.insert(ca, cb);
        }

        if let Some(mapped_a) = map_ba.find(&cb) {
            if mapped_a != ca {
                return false;
            }
        } else {
            map_ba.insert(cb, ca);
        }
    }

    true
}
