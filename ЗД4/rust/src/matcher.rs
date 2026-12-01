use crate::array::Array;

pub fn is_match(s: &str, p: &str) -> bool {
    let mut text_arr = Array::new();
    for c in s.chars() {
        text_arr.push_back(c);
    }

    let mut pat_arr = Array::new();
    for c in p.chars() {
        pat_arr.push_back(c);
    }

    let n = text_arr.len();
    let m = pat_arr.len();
    let cols = m + 1;
    let total_cells = (n + 1) * cols;

    let mut dp = Array::new();
    for _ in 0..total_cells {
        dp.push_back(false);
    }

    let _ = dp.set(0, true);

    for j in 1..=m {
        if *pat_arr.get(j - 1).unwrap() == '*' {
            let prev = *dp.get(j - 1).unwrap();
            let _ = dp.set(j, prev);
        }
    }

    for i in 1..=n {
        for j in 1..=m {
            let p_char = *pat_arr.get(j - 1).unwrap();
            let s_char = *text_arr.get(i - 1).unwrap();

            if p_char == '?' || p_char == s_char {
                let diag = *dp.get((i - 1) * cols + (j - 1)).unwrap();
                let _ = dp.set(i * cols + j, diag);
            } else if p_char == '*' {
                let zero = *dp.get(i * cols + (j - 1)).unwrap();
                let one_or_more = *dp.get((i - 1) * cols + j).unwrap();
                let _ = dp.set(i * cols + j, zero || one_or_more);
            } else {
                let _ = dp.set(i * cols + j, false);
            }
        }
    }

    *dp.get(n * cols + m).unwrap()
}
