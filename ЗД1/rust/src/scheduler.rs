use crate::stack::Stack;
use std::collections::HashMap;

pub struct ScheduleResult {
    pub possible: bool,
    pub order: Vec<String>,
    pub cycle: Vec<String>,
    pub explanation: String,
}

fn get_or_add_id(name: &str, map: &mut HashMap<String, usize>, names: &mut Vec<String>) -> usize {
    if let Some(&id) = map.get(name) {
        return id;
    }
    let id = names.len();
    map.insert(name.to_string(), id);
    names.push(name.to_string());
    id
}

pub fn check_task_schedule(tasks: &[String], dependencies: &[(String, String)]) -> ScheduleResult {
    let mut task_to_id = HashMap::new();
    let mut id_to_task = Vec::new();

    for t in tasks {
        get_or_add_id(t, &mut task_to_id, &mut id_to_task);
    }
    for (a, b) in dependencies {
        get_or_add_id(a, &mut task_to_id, &mut id_to_task);
        get_or_add_id(b, &mut task_to_id, &mut id_to_task);
    }

    let n = id_to_task.len();
    if n == 0 {
        return ScheduleResult {
            possible: true,
            order: Vec::new(),
            cycle: Vec::new(),
            explanation: "Список задач пуст.".to_string(),
        };
    }

    let mut adj = vec![Vec::new(); n];
    let mut in_degree = vec![0usize; n];
    for (a, b) in dependencies {
        let u = task_to_id[b];
        let v = task_to_id[a];
        adj[u].push(v);
        in_degree[v] += 1;
    }

    let mut ready_stack = Stack::new();
    for (i, &deg) in in_degree.iter().enumerate() {
        if deg == 0 {
            ready_stack.push(i);
        }
    }

    let mut topo_order = Vec::new();
    while let Some(u) = ready_stack.pop_silent() {
        topo_order.push(u);
        for &v in &adj[u] {
            in_degree[v] -= 1;
            if in_degree[v] == 0 {
                ready_stack.push(v);
            }
        }
    }

    if topo_order.len() == n {
        let order: Vec<String> = topo_order.into_iter().map(|id| id_to_task[id].clone()).collect();
        let mut explanation = String::from("Сначала выполняем ");
        for (i, item) in order.iter().enumerate() {
            if i > 0 {
                explanation.push_str(if i + 1 == order.len() {
                    " и, наконец, задачу "
                } else {
                    ", затем задачу "
                });
            } else {
                explanation.push_str("задачу ");
            }
            explanation.push_str(item);
        }

        return ScheduleResult {
            possible: true,
            order,
            cycle: Vec::new(),
            explanation,
        };
    }

    let mut color = vec![0u8; n];
    let mut parent = vec![None; n];
    let mut cycle_start = None;
    let mut cycle_end = None;

    for start_node in 0..n {
        if color[start_node] != 0 {
            continue;
        }

        let mut dfs_stack = Stack::new();
        dfs_stack.push(start_node);
        let mut next_edge = vec![0usize; n];

        while !dfs_stack.is_empty() {
            let u = *dfs_stack.top().unwrap();
            if color[u] == 0 {
                color[u] = 1;
            }

            if next_edge[u] < adj[u].len() {
                let v = adj[u][next_edge[u]];
                next_edge[u] += 1;

                if color[v] == 0 {
                    parent[v] = Some(u);
                    dfs_stack.push(v);
                } else if color[v] == 1 {
                    cycle_start = Some(v);
                    cycle_end = Some(u);
                    break;
                }
            } else {
                color[u] = 2;
                dfs_stack.pop_silent();
            }
        }

        if cycle_start.is_some() {
            break;
        }
    }

    let mut cycle_nodes = Vec::new();
    let explanation = if let (Some(start), Some(end)) = (cycle_start, cycle_end) {
        let mut cycle_stack = Stack::new();
        let mut curr = end;
        cycle_stack.push(curr);
        while curr != start {
            if let Some(p) = parent[curr] {
                curr = p;
                cycle_stack.push(curr);
            } else {
                break;
            }
        }

        while let Some(id) = cycle_stack.pop_silent() {
            cycle_nodes.push(id_to_task[id].clone());
        }

        format!(
            "Зависимости задач {} образуют цикл, поэтому выполнение всех задач невозможно.",
            cycle_nodes.join(", ")
        )
    } else {
        "Обнаружены циклические зависимости между задачами.".to_string()
    };

    ScheduleResult {
        possible: false,
        order: Vec::new(),
        cycle: cycle_nodes,
        explanation,
    }
}

pub fn print_result(res: &ScheduleResult) {
    if res.possible {
        println!("Вывод: Возможно");
        println!("Порядок выполнения: {}", res.order.join(" -> "));
        println!("Объяснение: {}", res.explanation);
    } else {
        println!("Вывод: Невозможно");
        println!("Объяснение: {}", res.explanation);
    }
}
