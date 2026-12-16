// Практична робота №3. Алгоритми на графах: матриця, BFS, DFS, Дейкстра
// Варіант 3. Вершини: A B C D E F. Старт: A. Ціль: F.
// Ребра (неорієнтовані): A-B 1, A-C 4, B-D 2, C-D 3, C-E 6, D-F 5, E-F 1

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <climits>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const int N = 6;                       // кількість вершин
const char NAMES[N] = {'A', 'B', 'C', 'D', 'E', 'F'};
const int INF = INT_MAX;

struct Edge { int to, w; };

int idx(char c) { return c - 'A'; }    // літера -> індекс (A=0)

int mat[N][N];                         // матриця суміжності (0 = ребра немає)
vector<Edge> adj[N];                   // список суміжності

void addEdge(char a, char b, int w) {
    int u = idx(a), v = idx(b);
    mat[u][v] = mat[v][u] = w;         // неорієнтований граф -> симетрія
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
}

void buildGraph() {
    addEdge('A', 'B', 1);
    addEdge('A', 'C', 4);
    addEdge('B', 'D', 2);
    addEdge('C', 'D', 3);
    addEdge('C', 'E', 6);
    addEdge('D', 'F', 5);
    addEdge('E', 'F', 1);
    // сусідів беремо за алфавітом
    for (int i = 0; i < N; i++)
        sort(adj[i].begin(), adj[i].end(),
             [](const Edge& x, const Edge& y) { return x.to < y.to; });
}

void printMatrix() {
    cout << "Матриця суміжності:\n    ";
    for (int j = 0; j < N; j++) cout << setw(3) << NAMES[j];
    cout << "\n";
    for (int i = 0; i < N; i++) {
        cout << "  " << NAMES[i] << " ";
        for (int j = 0; j < N; j++) cout << setw(3) << mat[i][j];
        cout << "\n";
    }
}

void printList() {
    cout << "\nСписок суміжності:\n";
    for (int i = 0; i < N; i++) {
        cout << "  " << NAMES[i] << ": ";
        for (size_t k = 0; k < adj[i].size(); k++) {
            cout << NAMES[adj[i][k].to] << "(" << adj[i][k].w << ")";
            if (k + 1 < adj[i].size()) cout << ", ";
        }
        cout << "\n";
    }
}

string setToStr(const vector<bool>& vis) {
    string s = "{";
    bool first = true;
    for (int i = 0; i < N; i++)
        if (vis[i]) { if (!first) s += ","; s += NAMES[i]; first = false; }
    return s + "}";
}

string queueToStr(queue<int> q) {
    string s = "[";
    bool first = true;
    while (!q.empty()) {
        if (!first) s += ",";
        s += NAMES[q.front()]; q.pop(); first = false;
    }
    return s + "]";
}

// ---------- BFS ----------
void bfs(int start) {
    vector<bool> vis(N, false);
    vector<int> dist(N, -1);
    vector<int> order;
    queue<int> q;
    q.push(start); vis[start] = true; dist[start] = 0;
    cout << "\nBFS від " << NAMES[start] << ":\n";
    cout << "  Крок 0: черга=" << queueToStr(q) << " відвідані=" << setToStr(vis) << "\n";
    int step = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (auto& e : adj[u]) {
            if (!vis[e.to]) {
                vis[e.to] = true;
                dist[e.to] = dist[u] + 1;
                q.push(e.to);
            }
        }
        cout << "  Крок " << step++ << ": взяли " << NAMES[u]
             << " черга=" << queueToStr(q) << " відвідані=" << setToStr(vis) << "\n";
    }
    cout << "  Порядок обходу BFS: ";
    for (int v : order) cout << NAMES[v] << " ";
    cout << "\n  Відстані (кількість ребер): ";
    for (int i = 0; i < N; i++) cout << NAMES[i] << "=" << dist[i] << " ";
    cout << "\n";
}

// ---------- DFS ----------
void dfsRec(int u, vector<bool>& vis, vector<int>& order) {
    vis[u] = true;
    order.push_back(u);
    for (auto& e : adj[u])
        if (!vis[e.to]) dfsRec(e.to, vis, order);
}

void dfs(int start) {
    vector<bool> vis(N, false);
    vector<int> order;
    dfsRec(start, vis, order);
    cout << "\nDFS від " << NAMES[start] << " (сусіди за алфавітом):\n";
    cout << "  Порядок входження: ";
    for (int v : order) cout << NAMES[v] << " ";
    cout << "\n";
}

// ---------- Дейкстра ----------
void dijkstra(int start, int target) {
    vector<int> dist(N, INF), prev(N, -1);
    vector<bool> done(N, false);
    dist[start] = 0;
    cout << "\nДейкстра від " << NAMES[start] << " до " << NAMES[target] << ":\n";
    for (int step = 1; step <= N; step++) {
        int u = -1;
        for (int i = 0; i < N; i++)
            if (!done[i] && dist[i] != INF && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;
        done[u] = true;
        cout << "  Крок " << step << ": обрали " << NAMES[u] << " (d=" << dist[u] << ")";
        string upd;
        for (auto& e : adj[u]) {
            if (!done[e.to] && dist[u] + e.w < dist[e.to]) {
                dist[e.to] = dist[u] + e.w;
                prev[e.to] = u;
                upd += string(" ") + NAMES[e.to] + "=" + to_string(dist[e.to]) + ";";
            }
        }
        cout << (upd.empty() ? " оновлень немає" : " оновили:" + upd) << "\n";
        if (u == target) break;
    }
    cout << "  Найкоротша відстань до " << NAMES[target] << " = " << dist[target] << "\n";
    vector<int> path;
    for (int v = target; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    cout << "  Шлях: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << NAMES[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);          // щоб кирилиця коректно виводилась у консолі Windows
#endif
    buildGraph();
    int start = idx('A'), target = idx('F');
    printMatrix();
    printList();
    bfs(start);
    dfs(start);
    dijkstra(start, target);
    return 0;
}
