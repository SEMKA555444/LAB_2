#pragma once

#include <string>
#include <utility>
#include <vector>

using namespace std;

struct ScheduleResult {
    bool possible;
    vector<string> order;
    vector<string> cycle;
    string explanation;
};

bool parseInput(const string& input, vector<string>& tasks, vector<pair<string, string>>& dependencies);
ScheduleResult checkTaskSchedule(const vector<string>& tasks, const vector<pair<string, string>>& dependencies);
void printResult(const ScheduleResult& res);
