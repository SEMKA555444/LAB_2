#include "scheduler.hpp"
#include "data_structures/Stack.hpp"
#include <cctype>
#include <iostream>
#include <map>
#include <sstream>

using namespace std;

static vector<string> extractWords(const string& str) {
    vector<string> items;
    string cur;
    bool inQuotes = false;
    for (char c : str) {
        if (c == '\'' || c == '\"') {
            if (inQuotes) {
                if (!cur.empty()) {
                    items.push_back(cur);
                    cur.clear();
                }
                inQuotes = false;
            } else {
                inQuotes = true;
            }
        } else if (inQuotes) {
            cur += c;
        } else if (!isspace(static_cast<unsigned char>(c)) && c != ',') {
            cur += c;
        } else if (!cur.empty()) {
            items.push_back(cur);
            cur.clear();
        }
    }
    if (!cur.empty()) items.push_back(cur);
    return items;
}

bool parseInput(const string& input, vector<string>& tasks, vector<pair<string, string>>& dependencies) {
    tasks.clear();
    dependencies.clear();

    size_t posTasks = input.find("задачи");
    size_t posDeps = input.find("зависимости");

    if (posTasks == string::npos && posDeps == string::npos) {
        size_t semi = input.find(';');
        if (semi != string::npos) {
            stringstream ssTasks(input.substr(0, semi));
            string t;
            while (ssTasks >> t) tasks.push_back(t);

            stringstream ssDeps(input.substr(semi + 1));
            string u, v;
            while (ssDeps >> u >> v) {
                dependencies.push_back({u, v});
            }
            return !tasks.empty();
        }
        return false;
    }

    if (posTasks != string::npos) {
        size_t openBracket = input.find('[', posTasks);
        size_t closeBracket = input.find(']', openBracket);
        if (openBracket != string::npos && closeBracket != string::npos) {
            tasks = extractWords(input.substr(openBracket + 1, closeBracket - openBracket - 1));
        }
    }

    if (posDeps != string::npos) {
        size_t openBracket = input.find('[', posDeps);
        size_t closeBracket = input.find(']', openBracket);
        if (openBracket != string::npos && closeBracket != string::npos) {
            string depsStr = input.substr(openBracket + 1, closeBracket - openBracket - 1);
            size_t p = 0;
            while (p < depsStr.size()) {
                size_t pOpen = depsStr.find('(', p);
                if (pOpen == string::npos) break;
                size_t pClose = depsStr.find(')', pOpen);
                if (pClose == string::npos) break;
                vector<string> items = extractWords(depsStr.substr(pOpen + 1, pClose - pOpen - 1));
                if (items.size() >= 2) {
                    dependencies.push_back({items[0], items[1]});
                }
                p = pClose + 1;
            }
        }
    }

    return !tasks.empty();
}

static int getOrAddTaskId(const string& name, map<string, int>& taskToId, vector<string>& idToTask) {
    if (taskToId.find(name) == taskToId.end()) {
        taskToId[name] = idToTask.size();
        idToTask.push_back(name);
    }
    return taskToId[name];
}

ScheduleResult checkTaskSchedule(const vector<string>& tasks, const vector<pair<string, string>>& dependencies) {
    ScheduleResult result;
    result.possible = false;

    map<string, int> taskToId;
    vector<string> idToTask;
    for (const string& t : tasks) {
        getOrAddTaskId(t, taskToId, idToTask);
    }
    for (const auto& dep : dependencies) {
        getOrAddTaskId(dep.first, taskToId, idToTask);
        getOrAddTaskId(dep.second, taskToId, idToTask);
    }

    int n = idToTask.size();
    if (n == 0) {
        result.possible = true;
        result.explanation = "Список задач пуст.";
        return result;
    }

    vector<vector<int>> adj(n);
    vector<int> inDegree(n, 0);
    for (const auto& dep : dependencies) {
        int u = taskToId[dep.second];
        int v = taskToId[dep.first];
        adj[u].push_back(v);
        inDegree[v]++;
    }

    Stack<int> readyStack;
    init(&readyStack);
    for (int i = 0; i < n; ++i) {
        if (inDegree[i] == 0) {
            push(&readyStack, i);
        }
    }

    vector<int> topoOrder;
    while (!isEmpty(&readyStack)) {
        int u = top(&readyStack);
        popSilent(&readyStack);
        topoOrder.push_back(u);

        for (int v : adj[u]) {
            inDegree[v]--;
            if (inDegree[v] == 0) {
                push(&readyStack, v);
            }
        }
    }
    clear(&readyStack);

    if (static_cast<int>(topoOrder.size()) == n) {
        result.possible = true;
        for (int id : topoOrder) {
            result.order.push_back(idToTask[id]);
        }
        ostringstream oss;
        oss << "Сначала выполняем ";
        for (size_t i = 0; i < result.order.size(); ++i) {
            if (i > 0) {
                oss << (i + 1 == result.order.size() ? " и, наконец, задачу " : ", затем задачу ");
            } else {
                oss << "задачу ";
            }
            oss << result.order[i];
        }
        result.explanation = oss.str();
        return result;
    }

    vector<int> color(n, 0);
    vector<int> parent(n, -1);
    int cycleStart = -1;
    int cycleEnd = -1;

    for (int startNode = 0; startNode < n && cycleStart == -1; ++startNode) {
        if (color[startNode] != 0) continue;

        Stack<int> dfsStack;
        init(&dfsStack);
        push(&dfsStack, startNode);
        vector<size_t> nextEdge(n, 0);

        while (!isEmpty(&dfsStack) && cycleStart == -1) {
            int u = top(&dfsStack);
            if (color[u] == 0) color[u] = 1;

            if (nextEdge[u] < adj[u].size()) {
                int v = adj[u][nextEdge[u]++];
                if (color[v] == 0) {
                    parent[v] = u;
                    push(&dfsStack, v);
                } else if (color[v] == 1) {
                    cycleStart = v;
                    cycleEnd = u;
                    break;
                }
            } else {
                color[u] = 2;
                popSilent(&dfsStack);
            }
        }
        clear(&dfsStack);
    }

    if (cycleStart != -1) {
        Stack<int> cycleStack;
        init(&cycleStack);

        int curr = cycleEnd;
        push(&cycleStack, curr);
        while (curr != cycleStart && curr != -1) {
            curr = parent[curr];
            push(&cycleStack, curr);
        }

        ostringstream oss;
        oss << "Зависимости задач ";
        bool first = true;
        while (!isEmpty(&cycleStack)) {
            int id = top(&cycleStack);
            popSilent(&cycleStack);
            result.cycle.push_back(idToTask[id]);
            if (!first) oss << ", ";
            oss << idToTask[id];
            first = false;
        }
        oss << " образуют цикл, поэтому выполнение всех задач невозможно.";
        result.explanation = oss.str();
        clear(&cycleStack);
    } else {
        result.explanation = "Обнаружены взаимные циклические зависимости между задачами.";
    }

    return result;
}

void printResult(const ScheduleResult& res) {
    if (res.possible) {
        cout << "Вывод: Возможно" << endl;
        cout << "Порядок выполнения: ";
        for (size_t i = 0; i < res.order.size(); ++i) {
            cout << res.order[i] << (i + 1 < res.order.size() ? " -> " : "");
        }
        cout << endl;
        cout << "Объяснение: " << res.explanation << endl;
    } else {
        cout << "Вывод: Невозможно" << endl;
        cout << "Объяснение: " << res.explanation << endl;
    }
}
