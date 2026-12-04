#include <iostream>
#include <list>
#include <queue>
#include <vector>
using namespace std;

class graph {
private:
    int v;
    list<int>* l;
public:
    graph(int v) {
        this->v = v;
        l = new list<int>[v];
    }

    void addedge(char u_char, char v_char) {
        int u = u_char - 'A';
        int w = v_char - 'A';
        l[u].push_back(w);
        l[w].push_back(u);
    }

    // Breadth-First Search (BFS)
    void BFS(char start_char) {
        vector<bool> visited(v, false);
        queue<int> q;

        int start = start_char - 'A';
        visited[start] = true;
        q.push(start);

        cout << "BFS Traversal starting from " << start_char << ": ";
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << char('A' + curr) << " ";

            for (list<int>::iterator it = l[curr].begin(); it != l[curr].end(); ++it) {
                if (!visited[*it]) {
                    visited[*it] = true;
                    q.push(*it);
                }
            }
        }
        cout << endl;
    }

    // Helper function for DFS
    void DFSUtil(int curr, vector<bool>& visited) {
        visited[curr] = true;
        cout << char('A' + curr) << " ";

        for (list<int>::iterator it = l[curr].begin(); it != l[curr].end(); ++it) {
            if (!visited[*it]) {
                DFSUtil(*it, visited);
            }
        }
    }

    // Depth-First Search (DFS)
    void DFS(char start_char) {
        vector<bool> visited(v, false);
        cout << "DFS Traversal starting from " << start_char << ": ";
        DFSUtil(start_char - 'A', visited);
        cout << endl;
    }

    ~graph() {
        delete[] l;
    }
};

int main() {
    graph g(6);
    g.addedge('A', 'B');
    g.addedge('A', 'D');
    g.addedge('A', 'F');
    g.addedge('B', 'D');
    g.addedge('B', 'E');
    g.addedge('D', 'E');
    g.addedge('D', 'F');
    g.addedge('E', 'C');
    g.addedge('E', 'F');
    g.addedge('F', 'C');

    g.BFS('A');
    g.DFS('A');

    return 0;
}
