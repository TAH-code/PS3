#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> indegree(numCourses, 0);

    for (auto p : prerequisites) {
        int course = p[0];
        int prereq = p[1];

        graph[prereq].push_back(course);
        indegree[course]++;
    }

    queue<int> q;

    for (int i = 0; i < numCourses; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    int completed = 0;

    while (!q.empty()) {
        int course = q.front();
        q.pop();
        completed++;

        for (int next : graph[course]) {
            indegree[next]--;

            if (indegree[next] == 0) {
                q.push(next);
            }
        }
    }

    return completed == numCourses;
}

int main() {
    int numCourses = 2;
    vector<vector<int>> prerequisites = {{1, 0}};
//FOR THE 2ND EXAMPLE, UNCOMMENT THE FOLLOWING LINE AND COMMENT OUT THE ABOVE LINE, so the program will check for the second example instead of the first one.
    //vector<vector<int>> prerequisites = {{1, 0}, {0, 1}};
    bool result = canFinish(numCourses, prerequisites);

    if (result) {
        cout << "true" << endl;
    } else {
        cout << "false" << endl;
    }

    return 0;
}