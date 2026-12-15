#include <iostream>
#include <string>
#include <ctime>
using namespace std;
const int RR = 65;
const int T = (RR / 10) % 10;
const int U = RR % 10;
const int TABLE_SIZE = 11 + (RR % 5);
const int V = 7;
void showBanner() {
    time_t now = time(0);
    char* dt = ctime(&now);
    cout << " DATA STRUCTURES AND ALGORITHMS\n";
    cout << " ASSIGNMENT 4\n";
    cout << "Student Name : Momina Bibi\n";
    cout << "Roll Number  : F24-0665\n";
    cout << "Section      : A\n";
    cout << "Personalized RR/T/U: " << RR << " / " << T << " / " << U << "\n";
    cout << "Date & Time  : " << (dt ? dt : "Unavailable\n");
}
int hashFunc(const string& key, int m) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++)
        sum += (unsigned char)key[i];
    return (sum + RR) % m;
}
struct ChainNode {
    string key;
    ChainNode* next;
};
struct HashChaining {
    int m;
    int count;
    int collisions;
    ChainNode* table[15];
    HashChaining(int size) {
        m = size;
        count = 0;
        collisions = 0;
        for (int i = 0; i < m; i++) table[i] = NULL;
    }
    void insert(const string& key) {
        int idx = hashFunc(key, m);
        if (table[idx] != NULL) collisions++;
        ChainNode* nn = new ChainNode;
        nn->key = key;
        nn->next = table[idx];
        table[idx] = nn;
        count++;
        cout << "Inserted: " << key << " at index " << idx;
        if (nn->next != NULL) cout << " (collision: bucket already occupied)";
        cout << endl;
    }
    bool search(const string& key) const {
        int idx = hashFunc(key, m);
        ChainNode* cur = table[idx];
        while (cur != NULL) {
            if (cur->key == key) return true;
            cur = cur->next;
        }
        return false;
    }
    void removeKey(const string& key) {
        int idx = hashFunc(key, m);
        ChainNode* cur = table[idx];
        ChainNode* prev = NULL;
        while (cur != NULL) {
            if (cur->key == key) {
                if (prev == NULL) table[idx] = cur->next;
                else prev->next = cur->next;
                delete cur;
                count--;
                cout << "Deleted " << key << " from index " << idx << endl;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "Key not found: " << key << endl;
    }
    void display() const {
        for (int i = 0; i < m; i++) {
            cout << "[" << i << "] -> ";
            ChainNode* cur = table[i];
            while (cur != NULL) {
                cout << cur->key << " -> ";
                cur = cur->next;
            }
            cout << "NULL\n";
        }
    }
    void clear() {
        for (int i = 0; i < m; i++) {
            ChainNode* cur = table[i];
            while (cur != NULL) {
                ChainNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = NULL;
        }
    }
};
struct HashProbing {
    int m;
    string table[15];
    bool occupied[15];
    int collisions;
    HashProbing(int size) {
        m = size;
        collisions = 0;
        for (int i = 0; i < m; i++) {
            table[i] = "";
            occupied[i] = false;
        }
    }
    void insert(const string& key) {
        int idx = hashFunc(key, m);
        int start = idx;
        while (occupied[idx]) {
            collisions++;
            cout << "Collision at index " << idx << " for " << key << "; probing next slot.\n";
            idx = (idx + 1) % m;
            if (idx == start) {
                cout << "Table Full! Could not insert " << key << endl;
                return;
            }
        }
        table[idx] = key;
        occupied[idx] = true;
        cout << "Inserted: " << key << " at final index " << idx << endl;
    }
    void display() const {
        for (int i = 0; i < m; i++) {
            if (occupied[i]) cout << "[" << i << "] " << table[i] << endl;
            else cout << "[" << i << "] EMPTY\n";
        }
        cout << "Total insertion collisions: " << collisions << endl;
    }
};
void part1Hash() {
    cout << "\n--- PART 1: HASH TABLE ---\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << "\n";
    cout << "m = 11 + (RR mod 5) = " << TABLE_SIZE << "\n";
    string keys[10] = {
        "Home of Momina Bibi", "University of Haripur",
        "Haripur District Hospital", "Haripur Central Library",
        "Haripur Main Bazaar", "Haripur Bus Station",
        "Haripur Railway Station", "Haripur Public School",
        "Haripur City Park", "Haripur Sports Complex"
    };
    cout << "\nHash Index Calculations:\n";
    for (int i = 0; i < 10; i++)
        cout << keys[i] << " -> " << hashFunc(keys[i], TABLE_SIZE) << endl;
    cout << "\nA) SEPARATE CHAINING\n";
    HashChaining hc(TABLE_SIZE);
    for (int i = 0; i < 10; i++) hc.insert(keys[i]);
    cout << "\nComplete Chaining Table:\n";
    hc.display();
    cout << "Chaining insertion collisions (occupied bucket encounters): " << hc.collisions << endl;
    cout << "Search existing key (University of Haripur): "
         << (hc.search("University of Haripur") ? "FOUND" : "NOT FOUND") << endl;
    cout << "Search non-existing key (Haripur Airport): "
         << (hc.search("Haripur Airport") ? "FOUND" : "NOT FOUND") << endl;
    cout << "Load Factor before deletion = " << hc.count << " / " << TABLE_SIZE
         << " = " << (double)hc.count / TABLE_SIZE << endl;
    hc.removeKey("Haripur City Park");
    cout << "Table after deletion:\n";
    hc.display();
    cout << "Load Factor after deletion = " << hc.count << " / " << TABLE_SIZE
         << " = " << (double)hc.count / TABLE_SIZE << endl;
    cout << "\nB) LINEAR PROBING\n";
    HashProbing hp(TABLE_SIZE);
    for (int i = 0; i < 10; i++) hp.insert(keys[i]);
    cout << "\nComplete Linear Probing Table:\n";
    hp.display();
    cout << "\nComparison: Chaining counts a collision when a key enters an already occupied bucket. "
         << "Linear probing counts every occupied slot encountered while searching for an empty position. "
         << "Compare the two displayed counts for this data set.\n";
    hc.clear();
}
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
};
BSTNode* newBSTNode(int k) {
    BSTNode* n = new BSTNode;
    n->key = k;
    n->left = NULL;
    n->right = NULL;
    return n;
}
BSTNode* bstInsert(BSTNode* root, int k) {
    if (root == NULL) return newBSTNode(k);
    if (k < root->key) root->left = bstInsert(root->left, k);
    else root->right = bstInsert(root->right, k);
    return root;
}
void inorder(BSTNode* r) {
    if (r) { inorder(r->left); cout << r->key << " "; inorder(r->right); }
}
void preorder(BSTNode* r) {
    if (r) { cout << r->key << " "; preorder(r->left); preorder(r->right); }
}
void postorder(BSTNode* r) {
    if (r) { postorder(r->left); postorder(r->right); cout << r->key << " "; }
}
int bstHeight(BSTNode* r) {
    if (!r) return -1;
    int l = bstHeight(r->left), rr = bstHeight(r->right);
    return 1 + (l > rr ? l : rr);
}
int findMin(BSTNode* r) { while (r->left) r = r->left; return r->key; }
int findMax(BSTNode* r) { while (r->right) r = r->right; return r->key; }
bool bstSearch(BSTNode* r, int k) {
    if (!r) return false;
    if (k == r->key) return true;
    return k < r->key ? bstSearch(r->left, k) : bstSearch(r->right, k);
}
BSTNode* findMinNode(BSTNode* r) { while (r && r->left) r = r->left; return r; }
BSTNode* bstDelete(BSTNode* r, int k) {
    if (!r) return r;
    if (k < r->key) r->left = bstDelete(r->left, k);
    else if (k > r->key) r->right = bstDelete(r->right, k);
    else {
        if (!r->left) { BSTNode* t = r->right; delete r; return t; }
        if (!r->right) { BSTNode* t = r->left; delete r; return t; }
        BSTNode* succ = findMinNode(r->right);
        r->key = succ->key;
        r->right = bstDelete(r->right, succ->key);
    }
    return r;
}
void displayBST(BSTNode* root, int space = 0) {
    if (!root) return;
    space += 6;
    displayBST(root->right, space);
    cout << endl;
    for (int i = 6; i < space; i++) cout << ' ';
    cout << root->key << endl;
    displayBST(root->left, space);
}
void deleteBST(BSTNode* root) {
    if (!root) return;
    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
}
void part2BST() {
    cout << "\n--- PART 2: BINARY SEARCH TREE ---\n";
    int keys[10];
    for (int i = 0; i < 10; i++) keys[i] = (RR + 13 * i) % 100;
    cout << "Generated keys (in insertion order): ";
    for (int i = 0; i < 10; i++) cout << keys[i] << " ";
    cout << endl;
    BSTNode* root = NULL;
    for (int i = 0; i < 10; i++) root = bstInsert(root, keys[i]);
    cout << "BST structure before deletion (sideways):\n";
    displayBST(root);
    cout << "Inorder: "; inorder(root); cout << endl;
    cout << "Preorder: "; preorder(root); cout << endl;
    cout << "Postorder: "; postorder(root); cout << endl;
    cout << "Height (number of edges): " << bstHeight(root) << endl;
    cout << "Smallest key: " << findMin(root) << endl;
    cout << "Largest key: " << findMax(root) << endl;
    cout << "Search key_5 = " << keys[5] << ": "
         << (bstSearch(root, keys[5]) ? "FOUND" : "NOT FOUND") << endl;
    cout << "Deleting root key_0 = " << keys[0] << " using inorder successor where required.\n";
    root = bstDelete(root, keys[0]);
    cout << "Updated BST structure:\n";
    displayBST(root);
    cout << "Inorder after deletion: "; inorder(root); cout << endl;
    deleteBST(root);
}
struct AdjNode {
    int vertex;
    int weight;
    AdjNode* next;
};
string locNames[V];
AdjNode* adjList[V];
void initGraph() {
    locNames[0] = "University of Haripur";
    locNames[1] = "Haripur District Hospital";
    locNames[2] = "Haripur Main Bazaar";
    locNames[3] = "Haripur Bus Station";
    locNames[4] = "Haripur Central Library";
    locNames[5] = "Haripur City Park";
    locNames[6] = "Haripur Railway Station";
    for (int i = 0; i < V; i++) adjList[i] = NULL;
}
bool edgeExists(int a, int b) {
    AdjNode* p = adjList[a];
    while (p) { if (p->vertex == b) return true; p = p->next; }
    return false;
}
void addEdge(int a, int b, int w) {
    if (a < 0 || a >= V || b < 0 || b >= V || a == b || w <= 0 || edgeExists(a, b)) return;
    AdjNode* x = new AdjNode; x->vertex = b; x->weight = w; x->next = adjList[a]; adjList[a] = x;
    AdjNode* y = new AdjNode; y->vertex = a; y->weight = w; y->next = adjList[b]; adjList[b] = y;
}
void setupGraph() {
    initGraph();
    // These are the distances currently entered in the submitted source.
    // Verify/update them against Google Maps before taking final evidence.
    addEdge(0, 1, 4); addEdge(0, 2, 4); addEdge(0, 3, 5); addEdge(0, 4, 3);
    addEdge(1, 2, 2); addEdge(1, 5, 3); addEdge(2, 3, 2); addEdge(2, 4, 1);
    addEdge(2, 5, 2); addEdge(3, 6, 5); addEdge(4, 5, 2); addEdge(5, 6, 6);
}
int sortedNeighbours(int u, int out[V]) {
    int n = 0;
    AdjNode* p = adjList[u];
    while (p) { out[n++] = p->vertex; p = p->next; }
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (locNames[out[j]] < locNames[out[i]]) {
                int t = out[i]; out[i] = out[j]; out[j] = t;
            }
        }
    }
    return n;
}
void showAdjList() {
    cout << "\nAdjacency List (neighbour: distance):\n";
    for (int i = 0; i < V; i++) {
        cout << i << " - " << locNames[i] << " -> ";
        AdjNode* p = adjList[i];
        while (p) { cout << "(" << p->vertex << ": " << locNames[p->vertex] << ", " << p->weight << " km) "; p = p->next; }
        cout << endl;
    }
}
void bfs(int start) {
    bool visited[V] = {false};
    int q[50], front = 0, rear = 0;
    q[rear++] = start; visited[start] = true;
    cout << "BFS from " << start << ": ";
    while (front < rear) {
        int u = q[front++]; cout << u << " ";
        int neighbours[V]; int n = sortedNeighbours(u, neighbours);
        for (int i = 0; i < n; i++) {
            int v = neighbours[i];
            if (!visited[v]) { visited[v] = true; q[rear++] = v; }
        }
    }
    cout << endl;
}
void dfsUtil(int u, bool visited[]) {
    visited[u] = true; cout << u << " ";
    int neighbours[V]; int n = sortedNeighbours(u, neighbours);
    for (int i = 0; i < n; i++) if (!visited[neighbours[i]]) dfsUtil(neighbours[i], visited);
}
void freeGraph() {
    for (int i = 0; i < V; i++) {
        AdjNode* p = adjList[i];
        while (p) { AdjNode* t = p; p = p->next; delete t; }
        adjList[i] = NULL;
    }
}
void part3Graph() {
    cout << "\n--- PART 3: GRAPH, BFS AND DFS ---\n";
    setupGraph();
    for (int i = 0; i < V; i++) cout << i << " - " << locNames[i] << endl;
    cout << "Start = RR mod 7 = 65 mod 7 = 2\n";
    cout << "Destination = (RR + 3) mod 7 = 68 mod 7 = 5\n";
    cout << "Travel mode entered in source: Car\n";
    showAdjList();
    bfs(2);
    bool visited[V] = {false};
    cout << "DFS from 2: "; dfsUtil(2, visited); cout << endl;
    cout << "Road connections (undirected): 12\n";
    cout << "IMPORTANT: confirm all 12 entered distances with Google Maps and include at least 3 original route screenshots.\n";
    freeGraph();
}
struct HeapNode { int dist; int vertex; };
bool heapLess(const HeapNode& a, const HeapNode& b) {
    if (a.dist != b.dist) return a.dist < b.dist;
    return a.vertex < b.vertex;
}
struct MinHeap {
    HeapNode arr[200];
    int size;
    int operationCount;
    MinHeap() { size = 0; operationCount = 0; }
    void swapNode(int a, int b) { HeapNode t = arr[a]; arr[a] = arr[b]; arr[b] = t; }
    void displayHeap() const {
        cout << "Heap array = [ ";
        for (int i = 0; i < size; i++) cout << "(" << arr[i].dist << "," << arr[i].vertex << ") ";
        cout << "]\n";
    }
    void recordOperation(const string& label) {
        operationCount++;
        if (operationCount <= 5) {
            cout << "Heap operation " << operationCount << ": " << label << endl;
            displayHeap();
        }
    }
    bool insertHeap(int d, int v) {
        if (size >= 200) return false;
        HeapNode hn; hn.dist = d; hn.vertex = v;
        arr[size] = hn;
        int i = size++;
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heapLess(arr[i], arr[p])) { swapNode(i, p); i = p; }
            else break;
        }
        recordOperation("insert(" + to_string(d) + ", vertex " + to_string(v) + ")");
        return true;
    }
    HeapNode extractMin() {
        HeapNode mn = arr[0];
        arr[0] = arr[size - 1]; size--;
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, smallest = i;
            if (l < size && heapLess(arr[l], arr[smallest])) smallest = l;
            if (r < size && heapLess(arr[r], arr[smallest])) smallest = r;
            if (smallest != i) { swapNode(i, smallest); i = smallest; }
            else break;
        }
        recordOperation("extractMin() -> (" + to_string(mn.dist) + ", vertex " + to_string(mn.vertex) + ")");
        return mn;
    }
    bool empty() const { return size == 0; }
};
void printPath(int vertex, int prev[], int start, int path[], int& length) {
    if (vertex == -1) return;
    printPath(prev[vertex], prev, start, path, length);
    path[length++] = vertex;
}
void part4Dijkstra() {
    cout << "\n--- PART 4: DIJKSTRA WITH OWN BINARY MIN-HEAP ---\n";
    setupGraph();
    const int start = 2, dest = 5, INF = 1000000000;
    int dist[V], prev[V];
    for (int i = 0; i < V; i++) { dist[i] = INF; prev[i] = -1; }
    dist[start] = 0;
    MinHeap heap;
    heap.insertHeap(0, start);
    while (!heap.empty()) {
        HeapNode cur = heap.extractMin();
        int u = cur.vertex;
        if (cur.dist > dist[u]) continue;
        AdjNode* p = adjList[u];
        while (p) {
            int v = p->vertex;
            int newDist = dist[u] + p->weight;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                heap.insertHeap(newDist, v);
            }
            p = p->next;
        }
    }
    cout << "\nShortest distances from vertex " << start << ":\n";
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) cout << "To " << i << " (" << locNames[i] << ") = UNREACHABLE\n";
        else cout << "To " << i << " (" << locNames[i] << ") = " << dist[i] << " km\n";
    }
    int path[V], length = 0;
    if (dist[dest] == INF) cout << "No path exists to destination.\n";
    else {
        printPath(dest, prev, start, path, length);
        cout << "Shortest path from " << start << " to " << dest << ": ";
        for (int i = 0; i < length; i++) {
            cout << path[i];
            if (i + 1 < length) cout << " -> ";
        }
        cout << "\nPath locations: ";
        for (int i = 0; i < length; i++) {
            cout << locNames[path[i]];
            if (i + 1 < length) cout << " -> ";
        }
        cout << "\nTotal distance: " << dist[dest] << " km\n";
    }
    cout << "The min-heap selects the currently smallest tentative distance efficiently. "
         << "With an adjacency list and binary min-heap, Dijkstra's complexity is O((V + E) log V).\n";
    freeGraph();
}
void topoRun(int mat[6][6], string courses[6]) {
    int indeg[6] = {0};
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++)
            if (mat[i][j]) indeg[j]++;
    cout << "Indegrees: ";
    for (int i = 0; i < 6; i++) cout << courses[i] << "=" << indeg[i] << " | ";
    cout << endl;
    int q[10], front = 0, rear = 0;
    for (int i = 0; i < 6; i++) if (indeg[i] == 0) q[rear++] = i;
    int processed = 0;
    cout << "Topological order: ";
    while (front < rear) {
        int u = q[front++];
        processed++;
        cout << courses[u] << " -> ";
        for (int v = 0; v < 6; v++) {
            if (mat[u][v]) {
                indeg[v]--;
                if (indeg[v] == 0) q[rear++] = v;
            }
        }
    }
    cout << "END\nProcessed = " << processed << " / 6\n";
    if (processed < 6) cout << "CYCLE DETECTED: no valid topological ordering exists.\n";
    else cout << "Valid ordering: no cycle detected.\n";
}

void part5Topo() {
    cout << "\n--- PART 5: TOPOLOGICAL SORTING AND CYCLE DETECTION ---\n";
    string courses[6] = {
        "Programming Fundamentals", "OOP", "Data Structures",
        "Algorithms", "Database Systems", "Software Engineering"
    };
    int adj[6][6];
    for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) adj[i][j] = 0;
    adj[0][1] = 1;
    adj[1][2] = 1;
    adj[2][3] = 1;
    adj[2][4] = 1;
    adj[3][5] = 1;
    adj[4][5] = 1;

    cout << "Dependency edges:\n";
    cout << "Programming Fundamentals -> OOP\nOOP -> Data Structures\n"
         << "Data Structures -> Algorithms\nData Structures -> Database Systems\n"
         << "Algorithms -> Software Engineering\nDatabase Systems -> Software Engineering\n";
    cout << "\n1) Initial graph (acyclic):\n";
    topoRun(adj, courses);
    cout << "\n2) Add reverse of existing edge PF -> OOP, namely OOP -> PF:\n";
    adj[1][0] = 1;
    topoRun(adj, courses);
}

int main() {
    showBanner();
    int choice;
    do {
        cout << "\nMENU \n";
        cout << "1. Part 1 - Hash Table\n";
        cout << "2. Part 2 - Binary Search Tree\n";
        cout << "3. Part 3 - Graph, BFS and DFS\n";
        cout << "4. Part 4 - Dijkstra\n";
        cout << "5. Part 5 - Topological Sorting\n";
        cout << "6. Run All Parts\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a menu number.\n";
            choice = -1;
            continue;
        }
        if (choice == 1) part1Hash();
        else if (choice == 2) part2BST();
        else if (choice == 3) part3Graph();
        else if (choice == 4) part4Dijkstra();
        else if (choice == 5) part5Topo();
        else if (choice == 6) {
            part1Hash(); part2BST(); part3Graph(); part4Dijkstra(); part5Topo();
        }
        else if (choice != 0) cout << "Invalid choice. Select 0 to 6.\n";
    } while (choice != 0);
    cout << "Thank you!\n";
    return 0;
}
