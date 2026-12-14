// ============================================================================
//  INSTITUTE OF SPACE TECHNOLOGY - Department of Computing
//  Data Structures Project| Spring 2026 | Instructor: Ma'am Iffrah
//  PROJECT: Retro Arcade Game Hub (console version)
//  Team: Abira Farooqi (251301045), Naima Kanwal (251301036), Aliza Khan (251301007)
//
//  All five data structures are written manually (no STL containers):
//    1. Linked List : PlayerList, HistoryList  (register, leaderboard, history, search)
//    2. Queue       : WaitingQueue             (multiplayer waiting room)
//    3. Stack       : MoveStack                (Tic-Tac-Toe undo)
//    4. Tree        : GameTree                 (categories -> games -> levels)
//    5. Graph       : LevelGraph               (level map, BFS / DFS)
//
//  Compile:  g++ -std=c++11 -o arcade RetroArcadeHub.cpp
// ============================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ============================================================================
//  Small helpers (input validation, strings)
// ============================================================================
string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    return s;
}

string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
    return s.substr(a, b - a);
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput closed. Goodbye!\n"; exit(0); }
    return trim(s);
}

bool parseInt(const string& s, int& out) {
    if (s.empty() || s.size() > 6) return false;
    int v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + (s[i] - '0');
    }
    out = v;
    return true;
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        int v;
        if (parseInt(s, v) && v >= lo && v <= hi) return v;
        cout << "  [Error] Please enter a number between " << lo << " and " << hi << ".\n";
    }
}

void pauseScreen() { readLine("\nPress Enter to continue..."); }

void line(char c = '=', int n = 56) { cout << string(n, c) << "\n"; }

void title(const string& t) {
    cout << "\n";
    line();
    cout << "  " << t << "\n";
    line();
}

// Valid name: 3-15 chars, starts with a letter, letters/digits/space/underscore
bool validName(const string& n, string& err) {
    if (n.size() < 3 || n.size() > 15) { err = "Name must be 3-15 characters long."; return false; }
    char c = n[0];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) { err = "Name must start with a letter."; return false; }
    for (size_t i = 0; i < n.size(); i++) {
        char ch = n[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == ' ' || ch == '_';
        if (!ok) { err = "Only letters, digits, spaces and '_' are allowed."; return false; }
    }
    return true;
}

// ============================================================================
//  1. LINKED LIST  -  PlayerList (players + scores)
// ============================================================================
struct PlayerNode {
    int id;
    string name;
    int totalScore;
    int gamesPlayed;
    PlayerNode* next;
};

class PlayerList {
    PlayerNode* head;
    int count;
    int nextId;

public:
    PlayerList() : head(NULL), count(0), nextId(1) {}
    ~PlayerList() {
        while (head) { PlayerNode* t = head; head = head->next; delete t; }
    }

    int size() const { return count; }

    // Insert at the tail
    PlayerNode* insert(const string& name) {
        PlayerNode* n = new PlayerNode;
        n->id = nextId++;
        n->name = name;
        n->totalScore = 0;
        n->gamesPlayed = 0;
        n->next = NULL;
        if (!head) head = n;
        else {
            PlayerNode* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = n;
        }
        count++;
        return n;
    }

    // Case-insensitive search by name
    PlayerNode* search(const string& name) const {
        string key = toLower(name);
        for (PlayerNode* cur = head; cur; cur = cur->next)
            if (toLower(cur->name) == key) return cur;
        return NULL;
    }

    bool remove(const string& name) {
        string key = toLower(name);
        PlayerNode* prev = NULL;
        PlayerNode* cur = head;
        while (cur) {
            if (toLower(cur->name) == key) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Bubble sort (swap node data) - highest score first
    void sortByScore() {
        if (!head) return;
        bool swapped;
        do {
            swapped = false;
            for (PlayerNode* cur = head; cur->next; cur = cur->next) {
                if (cur->totalScore < cur->next->totalScore) {
                    swap(cur->id, cur->next->id);
                    swap(cur->name, cur->next->name);
                    swap(cur->totalScore, cur->next->totalScore);
                    swap(cur->gamesPlayed, cur->next->gamesPlayed);
                    swapped = true;
                }
            }
        } while (swapped);
    }

    void display() const {
        if (!head) { cout << "  (no players registered)\n"; return; }
        cout << left << setw(6) << "  ID" << setw(18) << "Name"
             << setw(10) << "Score" << "Games\n";
        line('-');
        for (PlayerNode* cur = head; cur; cur = cur->next)
            cout << "  " << left << setw(4) << cur->id << setw(18) << cur->name
                 << setw(10) << cur->totalScore << cur->gamesPlayed << "\n";
    }

    void displayLeaderboard() {
        sortByScore();
        if (!head) { cout << "  (no players registered)\n"; return; }
        cout << left << setw(8) << "  Rank" << setw(18) << "Name"
             << setw(10) << "Score" << "Games\n";
        line('-');
        int rank = 1;
        for (PlayerNode* cur = head; cur; cur = cur->next, rank++)
            cout << "  " << left << setw(6) << rank << setw(18) << cur->name
                 << setw(10) << cur->totalScore << cur->gamesPlayed << "\n";
    }
};

// ============================================================================
//  1b. LINKED LIST  -  HistoryList (one node per finished game)
// ============================================================================
struct HistoryNode {
    string player;
    string game;
    string level;
    int score;
    HistoryNode* next;
};

class HistoryList {
    HistoryNode* head;
    HistoryNode* tail;
    int count;

public:
    HistoryList() : head(NULL), tail(NULL), count(0) {}
    ~HistoryList() {
        while (head) { HistoryNode* t = head; head = head->next; delete t; }
    }

    void add(const string& player, const string& game, const string& level, int score) {
        HistoryNode* n = new HistoryNode;
        n->player = player; n->game = game; n->level = level; n->score = score;
        n->next = NULL;
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    // filter == "" shows everything; otherwise only that player's records
    int display(const string& filter = "") const {
        string key = toLower(filter);
        int shown = 0;
        for (HistoryNode* cur = head; cur; cur = cur->next) {
            if (!key.empty() && toLower(cur->player) != key) continue;
            if (shown == 0) {
                cout << left << setw(5) << "  #" << setw(16) << "Player"
                     << setw(16) << "Game" << setw(10) << "Level" << "Score\n";
                line('-');
            }
            shown++;
            cout << "  " << left << setw(3) << shown << setw(16) << cur->player
                 << setw(16) << cur->game << setw(10) << cur->level << cur->score << "\n";
        }
        if (shown == 0) cout << "  (no records found)\n";
        return shown;
    }

    // Delete every record of a player; returns how many were removed
    int removeFor(const string& player) {
        string key = toLower(player);
        int removed = 0;
        HistoryNode* prev = NULL;
        HistoryNode* cur = head;
        while (cur) {
            if (toLower(cur->player) == key) {
                HistoryNode* dead = cur;
                if (prev) prev->next = cur->next; else head = cur->next;
                if (dead == tail) tail = prev;
                cur = cur->next;
                delete dead;
                removed++; count--;
            } else { prev = cur; cur = cur->next; }
        }
        return removed;
    }
};

// ============================================================================
//  2. QUEUE (FIFO, linked nodes)  -  WaitingQueue
// ============================================================================
struct QNode { string name; QNode* next; };

class WaitingQueue {
    QNode* front;
    QNode* rear;
    int count;

public:
    WaitingQueue() : front(NULL), rear(NULL), count(0) {}
    ~WaitingQueue() { string tmp; while (dequeue(tmp)) {} }

    int size() const { return count; }
    bool isEmpty() const { return front == NULL; }

    void enqueue(const string& name) {
        QNode* n = new QNode; n->name = name; n->next = NULL;
        if (!rear) front = rear = n;
        else { rear->next = n; rear = n; }
        count++;
    }

    bool dequeue(string& out) {
        if (!front) return false;
        QNode* t = front;
        out = t->name;
        front = front->next;
        if (!front) rear = NULL;
        delete t;
        count--;
        return true;
    }

    bool peek(string& out) const {
        if (!front) return false;
        out = front->name;
        return true;
    }

    bool contains(const string& name) const {
        string key = toLower(name);
        for (QNode* c = front; c; c = c->next)
            if (toLower(c->name) == key) return true;
        return false;
    }

    void display() const {
        if (!front) { cout << "  (queue is empty)\n"; return; }
        cout << "  FRONT -> ";
        for (QNode* c = front; c; c = c->next) {
            cout << "[" << c->name << "]";
            if (c->next) cout << " -> ";
        }
        cout << " <- REAR\n";
    }
};

// ============================================================================
//  3. STACK (LIFO, linked nodes)  -  MoveStack (Tic-Tac-Toe undo)
// ============================================================================
struct Move { int row; int col; char symbol; };
struct SNode { Move mv; SNode* next; };

class MoveStack {
    SNode* top;
    int count;

public:
    MoveStack() : top(NULL), count(0) {}
    ~MoveStack() { Move m; while (pop(m)) {} }

    bool isEmpty() const { return top == NULL; }
    int size() const { return count; }

    void push(const Move& m) {
        SNode* n = new SNode; n->mv = m; n->next = top;
        top = n; count++;
    }

    bool pop(Move& out) {
        if (!top) return false;
        SNode* t = top;
        out = t->mv;
        top = top->next;
        delete t; count--;
        return true;
    }

    bool peek(Move& out) const {
        if (!top) return false;
        out = top->mv;
        return true;
    }

    void display() const {
        if (!top) { cout << "  (stack is empty)\n"; return; }
        cout << "  TOP -> ";
        for (SNode* c = top; c; c = c->next) {
            cout << c->mv.symbol << "(" << c->mv.row + 1 << "," << c->mv.col + 1 << ")";
            if (c->next) cout << " -> ";
        }
        cout << " <- BOTTOM\n";
    }
};

// ============================================================================
//  4. TREE (general tree: first-child / next-sibling)  -  GameTree
// ============================================================================
struct TNode {
    string name;
    TNode* firstChild;
    TNode* nextSibling;
};

class GameTree {
    TNode* root;

    TNode* findNode(TNode* n, const string& name) const {
        if (!n) return NULL;
        if (n->name == name) return n;
        for (TNode* c = n->firstChild; c; c = c->nextSibling) {
            TNode* r = findNode(c, name);
            if (r) return r;
        }
        return NULL;
    }

    void destroy(TNode* n) {
        if (!n) return;
        destroy(n->firstChild);
        destroy(n->nextSibling);
        delete n;
    }

    void preorder(TNode* n) const {            // node, then all children
        if (!n) return;
        cout << n->name << "  ";
        for (TNode* c = n->firstChild; c; c = c->nextSibling) preorder(c);
    }

    void inorder(TNode* n) const {             // first child, node, other children
        if (!n) return;
        TNode* c = n->firstChild;
        inorder(c);
        cout << n->name << "  ";
        if (c) for (c = c->nextSibling; c; c = c->nextSibling) inorder(c);
    }

    void postorder(TNode* n) const {           // all children, then node
        if (!n) return;
        for (TNode* c = n->firstChild; c; c = c->nextSibling) postorder(c);
        cout << n->name << "  ";
    }

    void indented(TNode* n, int depth) const {
        if (!n) return;
        cout << "  " << string(depth * 4, ' ') << (depth ? "+-- " : "") << n->name << "\n";
        for (TNode* c = n->firstChild; c; c = c->nextSibling) indented(c, depth + 1);
    }

public:
    GameTree() : root(NULL) {}
    ~GameTree() { destroy(root); }

    // parentName == "" creates the root
    bool insert(const string& parentName, const string& name) {
        TNode* n = new TNode; n->name = name; n->firstChild = NULL; n->nextSibling = NULL;
        if (parentName.empty()) {
            if (root) { delete n; return false; }
            root = n; return true;
        }
        TNode* p = findNode(root, parentName);
        if (!p) { delete n; return false; }
        if (!p->firstChild) p->firstChild = n;
        else {
            TNode* c = p->firstChild;
            while (c->nextSibling) c = c->nextSibling;
            c->nextSibling = n;
        }
        return true;
    }

    void showPreorder()  const { cout << "  Preorder : "; preorder(root);  cout << "\n"; }
    void showInorder()   const { cout << "  Inorder  : "; inorder(root);   cout << "\n"; }
    void showPostorder() const { cout << "  Postorder: "; postorder(root); cout << "\n"; }
    void showStructure() const { indented(root, 0); }
};

// ============================================================================
//  5. GRAPH (undirected, unweighted, adjacency list)  -  LevelGraph
// ============================================================================
const int MAXV = 12;

struct EdgeNode { int to; EdgeNode* next; };
struct IntQNode { int val; IntQNode* next; };

// tiny linked queue of ints used by BFS
class IntQueue {
    IntQNode* f; IntQNode* r;
public:
    IntQueue() : f(NULL), r(NULL) {}
    ~IntQueue() { while (!empty()) pop(); }
    bool empty() const { return f == NULL; }
    void push(int v) {
        IntQNode* n = new IntQNode; n->val = v; n->next = NULL;
        if (!r) f = r = n; else { r->next = n; r = n; }
    }
    int pop() {
        IntQNode* t = f; int v = t->val;
        f = f->next; if (!f) r = NULL;
        delete t; return v;
    }
};

class LevelGraph {
    string names[MAXV];
    EdgeNode* adj[MAXV];
    int V;

    void dfsRec(int u, bool visited[]) const {
        visited[u] = true;
        cout << names[u] << "  ";
        for (EdgeNode* e = adj[u]; e; e = e->next)
            if (!visited[e->to]) dfsRec(e->to, visited);
    }

public:
    LevelGraph() : V(0) { for (int i = 0; i < MAXV; i++) adj[i] = NULL; }
    ~LevelGraph() {
        for (int i = 0; i < V; i++)
            while (adj[i]) { EdgeNode* t = adj[i]; adj[i] = adj[i]->next; delete t; }
    }

    int vertexCount() const { return V; }
    string nameOf(int v) const { return names[v]; }

    int addVertex(const string& name) {
        if (V >= MAXV) return -1;
        names[V] = name;
        return V++;
    }

    bool connected(int u, int v) const {
        for (EdgeNode* e = adj[u]; e; e = e->next) if (e->to == v) return true;
        return false;
    }

    bool addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V || u == v || connected(u, v)) return false;
        EdgeNode* a = new EdgeNode; a->to = v; a->next = adj[u]; adj[u] = a;
        EdgeNode* b = new EdgeNode; b->to = u; b->next = adj[v]; adj[v] = b;
        return true;
    }

    int degree(int v) const {
        int d = 0;
        for (EdgeNode* e = adj[v]; e; e = e->next) d++;
        return d;
    }

    void displayMap() const {
        for (int i = 0; i < V; i++) {
            cout << "  [" << i + 1 << "] " << left << setw(14) << names[i]
                 << "(degree " << degree(i) << ") --> ";
            bool first = true;
            for (EdgeNode* e = adj[i]; e; e = e->next) {
                if (!first) cout << ", ";
                cout << names[e->to];
                first = false;
            }
            cout << "\n";
        }
    }

    void listNeighbours(int v) const {
        for (EdgeNode* e = adj[v]; e; e = e->next)
            cout << "    [" << e->to + 1 << "] " << names[e->to] << "\n";
    }

    // BFS: shortest path (fewest steps) from src to dst
    void bfsPath(int src, int dst) const {
        bool visited[MAXV];
        int parent[MAXV];
        for (int i = 0; i < MAXV; i++) { visited[i] = false; parent[i] = -1; }
        IntQueue q;
        visited[src] = true;
        q.push(src);
        cout << "  BFS visit order: ";
        while (!q.empty()) {
            int u = q.pop();
            cout << names[u] << "  ";
            for (EdgeNode* e = adj[u]; e; e = e->next) {
                if (!visited[e->to]) {
                    visited[e->to] = true;
                    parent[e->to] = u;
                    q.push(e->to);
                }
            }
        }
        cout << "\n";
        if (!visited[dst]) { cout << "  No path exists.\n"; return; }
        // rebuild path (walk back through parents, then print in reverse)
        int path[MAXV], len = 0;
        for (int v = dst; v != -1; v = parent[v]) path[len++] = v;
        cout << "  Shortest path (" << len - 1 << " step(s)): ";
        for (int i = len - 1; i >= 0; i--) {
            cout << names[path[i]];
            if (i) cout << " -> ";
        }
        cout << "\n";
    }

    // DFS: every level reachable from src
    void dfsReach(int src) const {
        bool visited[MAXV];
        for (int i = 0; i < MAXV; i++) visited[i] = false;
        cout << "  DFS reachable levels: ";
        dfsRec(src, visited);
        cout << "\n";
    }
};

// ============================================================================
//  GLOBAL APP STATE
// ============================================================================
PlayerList   players;
HistoryList  history;
WaitingQueue waitingQueue;
GameTree     gameTree;
LevelGraph   levelGraph;
int          currentLevel = 0;   // vertex the player is standing on

const string GAME_NAMES[3]  = { "Snake", "Tic-Tac-Toe", "Memory Match" };
const string LEVEL_NAMES[3] = { "Easy", "Medium", "Hard" };

// vertex id = game * 3 + difficulty
int gameOf(int v)  { return v / 3; }
int diffOf(int v)  { return v % 3; }

void buildWorld() {
    // ---- Tree: Arcade Hub -> categories -> games -> levels
    gameTree.insert("", "Arcade Hub");
    gameTree.insert("Arcade Hub", "Arcade");
    gameTree.insert("Arcade Hub", "Board");
    gameTree.insert("Arcade Hub", "Puzzle");
    gameTree.insert("Arcade", "Snake");
    gameTree.insert("Board", "Tic-Tac-Toe");
    gameTree.insert("Puzzle", "Memory Match");
    for (int g = 0; g < 3; g++)
        for (int d = 0; d < 3; d++)
            gameTree.insert(GAME_NAMES[g], LEVEL_NAMES[d]);

    // ---- Graph: 9 level vertices
    for (int g = 0; g < 3; g++)
        for (int d = 0; d < 3; d++)
            levelGraph.addVertex(GAME_NAMES[g].substr(0, 5) + "-" + LEVEL_NAMES[d]);
    // inside a game: Easy - Medium - Hard
    for (int g = 0; g < 3; g++) {
        levelGraph.addEdge(g * 3, g * 3 + 1);
        levelGraph.addEdge(g * 3 + 1, g * 3 + 2);
    }
    // links between games
    levelGraph.addEdge(0, 3);  levelGraph.addEdge(3, 6);   // Easy levels
    levelGraph.addEdge(1, 4);  levelGraph.addEdge(4, 7);   // Medium levels
    levelGraph.addEdge(5, 8);                              // Hard levels
}

// Save a finished game: update player node + add a history record
void recordResult(PlayerNode* p, int level, int score) {
    if (!p) return;                       // guest players are not recorded
    p->totalScore += score;
    p->gamesPlayed++;
    history.add(p->name, GAME_NAMES[gameOf(level)], LEVEL_NAMES[diffOf(level)], score);
}

// ============================================================================
//  GAME 1: SNAKE  (turn based - type W/A/S/D then Enter)
// ============================================================================
int playSnake(int diff) {
    const int W = (diff == 2) ? 8 : 10;
    const int H = W;
    const bool wrap = (diff == 0);       // Easy: walls wrap around
    int sx[100], sy[100];
    int len = 3;
    for (int i = 0; i < len; i++) { sx[i] = W / 2 - i; sy[i] = H / 2; }
    int dx = 1, dy = 0;
    int foodX = 0, foodY = 0;
    int eaten = 0;

    // place food on a free cell
    for (;;) {
        foodX = rand() % W; foodY = rand() % H;
        bool onSnake = false;
        for (int i = 0; i < len; i++) if (sx[i] == foodX && sy[i] == foodY) onSnake = true;
        if (!onSnake) break;
    }

    cout << "\n  SNAKE (" << LEVEL_NAMES[diff] << ")  -  "
         << (wrap ? "walls wrap around" : "walls are deadly") << "\n";
    cout << "  Controls: W/A/S/D + Enter (just Enter = keep going), Q = quit\n";

    while (true) {
        // draw board
        cout << "\n  Score: " << eaten * 10 << "\n  +" << string(W, '-') << "+\n";
        for (int y = 0; y < H; y++) {
            cout << "  |";
            for (int x = 0; x < W; x++) {
                char ch = '.';
                if (x == foodX && y == foodY) ch = '*';
                for (int i = len - 1; i >= 0; i--)
                    if (sx[i] == x && sy[i] == y) ch = (i == 0) ? 'O' : 'o';
                cout << ch;
            }
            cout << "|\n";
        }
        cout << "  +" << string(W, '-') << "+\n";

        string in = toLower(readLine("  Move: "));
        if (in == "q") { cout << "  You quit the game.\n"; break; }
        if (in == "w" && dy != 1)  { dx = 0; dy = -1; }
        else if (in == "s" && dy != -1) { dx = 0; dy = 1; }
        else if (in == "a" && dx != 1)  { dx = -1; dy = 0; }
        else if (in == "d" && dx != -1) { dx = 1; dy = 0; }
        else if (!in.empty() && in != "w" && in != "a" && in != "s" && in != "d")
            cout << "  [Error] Use W, A, S, D or Q. Continuing straight.\n";

        int nx = sx[0] + dx, ny = sy[0] + dy;
        if (wrap) { nx = (nx + W) % W; ny = (ny + H) % H; }
        else if (nx < 0 || ny < 0 || nx >= W || ny >= H) {
            cout << "  *** You hit the wall! GAME OVER ***\n"; break;
        }

        bool eat = (nx == foodX && ny == foodY);
        int check = eat ? len : len - 1;      // the tail moves away if no food
        bool dead = false;
        for (int i = 0; i < check; i++) if (sx[i] == nx && sy[i] == ny) dead = true;
        if (dead) { cout << "  *** You bit yourself! GAME OVER ***\n"; break; }

        if (eat) len++;
        for (int i = len - 1; i > 0; i--) { sx[i] = sx[i - 1]; sy[i] = sy[i - 1]; }
        sx[0] = nx; sy[0] = ny;

        if (eat) {
            eaten++;
            if (len == W * H) { cout << "  *** Board full - YOU WIN! ***\n"; break; }
            for (;;) {
                foodX = rand() % W; foodY = rand() % H;
                bool onSnake = false;
                for (int i = 0; i < len; i++) if (sx[i] == foodX && sy[i] == foodY) onSnake = true;
                if (!onSnake) break;
            }
        }
    }
    int score = eaten * 10 * (diff + 1);     // harder level = more points
    cout << "  Final score: " << score << "\n";
    return score;
}

// ============================================================================
//  GAME 2: TIC-TAC-TOE  (2 players, Undo uses the MoveStack)
// ============================================================================
void drawBoard(char b[3][3]) {
    cout << "\n      1   2   3\n";
    for (int r = 0; r < 3; r++) {
        cout << "  " << r + 1 << "   ";
        for (int c = 0; c < 3; c++) {
            cout << b[r][c];
            if (c < 2) cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << "     ---+---+---\n";
    }
}

char winnerOf(char b[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (b[i][0] != ' ' && b[i][0] == b[i][1] && b[i][1] == b[i][2]) return b[i][0];
        if (b[0][i] != ' ' && b[0][i] == b[1][i] && b[1][i] == b[2][i]) return b[0][i];
    }
    if (b[1][1] != ' ' && b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[1][1];
    if (b[1][1] != ' ' && b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[1][1];
    return ' ';
}

// Returns 0 = draw/quit, 1 = player1 won, 2 = player2 won
// Scores are written to score1 / score2.
int playTicTacToe(const string& name1, const string& name2, int diff, int& score1, int& score2) {
    char board[3][3];
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) board[r][c] = ' ';
    MoveStack moves;
    int undoLeft = (diff == 0) ? 99 : (diff == 1 ? 2 : 0);   // Easy: unlimited, Medium: 2, Hard: none
    int turn = 0, placed = 0;
    score1 = score2 = 0;

    cout << "\n  TIC-TAC-TOE (" << LEVEL_NAMES[diff] << ")  " << name1 << " = X   vs   " << name2 << " = O\n";
    cout << "  Enter move as: row col (e.g. 2 3).  U = undo, Q = quit.\n";
    if (undoLeft == 0) cout << "  Undo is disabled on Hard.\n";
    else if (undoLeft < 99) cout << "  Undo limit: " << undoLeft << " per game.\n";

    while (true) {
        drawBoard(board);
        char sym = (turn == 0) ? 'X' : 'O';
        string who = (turn == 0) ? name1 : name2;
        string in = toLower(readLine("  " + who + " (" + string(1, sym) + ") move: "));

        if (in == "q") { cout << "  Game abandoned.\n"; return 0; }

        if (in == "u") {
            if (undoLeft <= 0) { cout << "  [Error] No undo available.\n"; continue; }
            Move m;
            if (!moves.pop(m)) { cout << "  [Error] Nothing to undo.\n"; continue; }
            board[m.row][m.col] = ' ';
            placed--;
            turn = 1 - turn;               // give the turn back
            if (undoLeft < 99) undoLeft--;
            cout << "  Undid " << m.symbol << " at (" << m.row + 1 << "," << m.col + 1 << ").\n";
            continue;
        }

        size_t sp = in.find(' ');
        int r, c;
        if (sp == string::npos || !parseInt(trim(in.substr(0, sp)), r) ||
            !parseInt(trim(in.substr(sp + 1)), c) || r < 1 || r > 3 || c < 1 || c > 3) {
            cout << "  [Error] Type row and column (1-3), e.g. \"2 3\".\n";
            continue;
        }
        r--; c--;
        if (board[r][c] != ' ') { cout << "  [Error] That cell is taken.\n"; continue; }

        board[r][c] = sym;
        Move m; m.row = r; m.col = c; m.symbol = sym;
        moves.push(m);
        placed++;

        char w = winnerOf(board);
        if (w != ' ') {
            drawBoard(board);
            cout << "\n  *** " << who << " wins! ***\n";
            int pts = 10 * (diff + 1);
            if (turn == 0) score1 = pts; else score2 = pts;
            return turn + 1;
        }
        if (placed == 9) {
            drawBoard(board);
            cout << "\n  It's a draw!\n";
            score1 = score2 = 5;
            return 0;
        }
        turn = 1 - turn;
    }
}

// ============================================================================
//  GAME 3: MEMORY MATCH
// ============================================================================
int playMemory(int diff) {
    const int pairs = (diff == 0) ? 4 : (diff == 1 ? 6 : 8);
    const int cards = pairs * 2;
    const int cols = 4;
    int face[16];
    bool shown[16], matched[16];

    for (int i = 0; i < pairs; i++) { face[2 * i] = i; face[2 * i + 1] = i; }
    for (int i = cards - 1; i > 0; i--) {          // Fisher-Yates shuffle
        int j = rand() % (i + 1);
        int t = face[i]; face[i] = face[j]; face[j] = t;
    }
    for (int i = 0; i < cards; i++) { shown[i] = false; matched[i] = false; }

    int found = 0, moves = 0;
    cout << "\n  MEMORY MATCH (" << LEVEL_NAMES[diff] << ")  -  find all " << pairs << " pairs.\n";

    while (found < pairs) {
        cout << "\n  Pairs found: " << found << "/" << pairs << "   Moves: " << moves << "\n\n";
        for (int i = 0; i < cards; i++) {
            if (i % cols == 0) cout << "   ";
            if (matched[i] || shown[i]) cout << "[ " << char('A' + face[i]) << " ]";
            else cout << "[" << setw(2) << i + 1 << " ]";
            cout << ((i % cols == cols - 1) ? "\n" : " ");
        }

        int a, b;
        while (true) {
            a = readInt("\n  Pick first card (1-" + to_string(cards) + "): ", 1, cards) - 1;
            if (matched[a]) { cout << "  [Error] Already matched.\n"; continue; }
            break;
        }
        shown[a] = true;
        while (true) {
            b = readInt("  Pick second card: ", 1, cards) - 1;
            if (b == a) { cout << "  [Error] Choose a different card.\n"; continue; }
            if (matched[b]) { cout << "  [Error] Already matched.\n"; continue; }
            break;
        }
        shown[b] = true;
        moves++;

        cout << "\n   Cards: " << char('A' + face[a]) << " and " << char('A' + face[b]) << "\n";
        if (face[a] == face[b]) {
            matched[a] = matched[b] = true;
            found++;
            cout << "   MATCH!\n";
        } else {
            cout << "   No match.\n";
            readLine("   Memorise them, then press Enter...");
            for (int k = 0; k < 40; k++) cout << "\n";   // hide the cards again
        }
        shown[a] = shown[b] = false;
    }
    int score = pairs * 20 - (moves - pairs) * 3;
    if (score < 10) score = 10;
    cout << "\n  *** All pairs found in " << moves << " moves! Score: " << score << " ***\n";
    return score;
}

// ============================================================================
//  SCREENS / MENUS
// ============================================================================
void welcomeScreen() {
    cout << "\n";
    line('*');
    cout << "*                                                      *\n";
    cout << "*          R E T R O   A R C A D E   H U B             *\n";
    cout << "*      A mini gaming platform built on Data Structures *\n";
    cout << "*                                                      *\n";
    line('*');
    cout << "  Team: Abira Farooqi | Naima Kanwal | Aliza Khan\n";
}

void registerPlayer() {
    title("PLAYER REGISTRATION");
    while (true) {
        string name = readLine("  Enter player name (or 0 to cancel): ");
        if (name == "0") return;
        string err;
        if (!validName(name, err)) { cout << "  [Error] " << err << "\n"; continue; }
        if (players.search(name)) { cout << "  [Error] That name is already taken.\n"; continue; }
        PlayerNode* p = players.insert(name);
        cout << "  Welcome, " << p->name << "! Your player ID is " << p->id << ".\n";
        return;
    }
}

// Ask for a registered player name; returns NULL if cancelled
PlayerNode* askRegisteredPlayer(const string& prompt) {
    if (players.size() == 0) { cout << "  [Error] No players registered yet. Register first.\n"; return NULL; }
    while (true) {
        string name = readLine(prompt + " (0 to cancel): ");
        if (name == "0") return NULL;
        PlayerNode* p = players.search(name);
        if (p) return p;
        cout << "  [Error] Player not found.\n";
    }
}

void playLevel(PlayerNode* p, int level) {
    int g = gameOf(level), d = diffOf(level);
    if (g == 0) {
        recordResult(p, level, playSnake(d));
    } else if (g == 1) {
        string opp = readLine("  Opponent name (registered player, or Enter for Guest): ");
        PlayerNode* o = NULL;
        if (!opp.empty()) {
            o = players.search(opp);
            if (!o) { cout << "  [Error] Not registered - playing against Guest.\n"; }
            else if (o == p) { cout << "  [Error] You cannot play yourself - playing against Guest.\n"; o = NULL; }
        }
        int s1, s2;
        playTicTacToe(p->name, o ? o->name : "Guest", d, s1, s2);
        recordResult(p, level, s1);
        recordResult(o, level, s2);
    } else {
        recordResult(p, level, playMemory(d));
    }
}

void playMenu() {
    title("PLAY");
    PlayerNode* p = askRegisteredPlayer("  Enter your player name");
    if (!p) return;
    while (true) {
        cout << "\n  Player: " << p->name << "   |   Current level: "
             << GAME_NAMES[gameOf(currentLevel)] << " - " << LEVEL_NAMES[diffOf(currentLevel)] << "\n";
        cout << "    1. Play this level\n";
        cout << "    2. Move to a connected level\n";
        cout << "    0. Back\n";
        int ch = readInt("  Choice: ", 0, 2);
        if (ch == 0) return;
        if (ch == 1) { playLevel(p, currentLevel); pauseScreen(); }
        else {
            cout << "\n  Connected levels:\n";
            levelGraph.listNeighbours(currentLevel);
            int to = readInt("  Go to level number (0 to stay): ", 0, levelGraph.vertexCount()) - 1;
            if (to < 0) continue;
            if (!levelGraph.connected(currentLevel, to)) {
                cout << "  [Error] That level is not connected to your current one.\n";
            } else {
                currentLevel = to;
                cout << "  Moved to " << GAME_NAMES[gameOf(to)] << " - " << LEVEL_NAMES[diffOf(to)] << ".\n";
            }
        }
    }
}

void leaderboardScreen() {
    title("LEADERBOARD");
    players.displayLeaderboard();
    pauseScreen();
}

void historyMenu() {
    while (true) {
        title("GAME HISTORY");
        cout << "    1. Show all records\n";
        cout << "    2. Search records by player name\n";
        cout << "    3. Delete a player's records\n";
        cout << "    0. Back\n";
        int ch = readInt("  Choice: ", 0, 3);
        if (ch == 0) return;
        if (ch == 1) { history.display(); }
        else {
            string name = readLine("  Player name: ");
            if (name.empty()) { cout << "  [Error] Name cannot be empty.\n"; continue; }
            if (ch == 2) {
                PlayerNode* p = players.search(name);
                if (p) cout << "  Total score: " << p->totalScore << " in " << p->gamesPlayed << " game(s)\n";
                history.display(name);
            } else {
                int n = history.removeFor(name);
                cout << "  Deleted " << n << " record(s).\n";
            }
        }
        pauseScreen();
    }
}

void queueMenu() {
    while (true) {
        title("WAITING QUEUE (multiplayer)");
        waitingQueue.display();
        cout << "\n    1. Join the queue\n";
        cout << "    2. Who is next? (peek)\n";
        cout << "    3. Start Tic-Tac-Toe with the next two players\n";
        cout << "    0. Back\n";
        int ch = readInt("  Choice: ", 0, 3);
        if (ch == 0) return;
        if (ch == 1) {
            PlayerNode* p = askRegisteredPlayer("  Your player name");
            if (!p) continue;
            if (waitingQueue.contains(p->name)) cout << "  [Error] You are already in the queue.\n";
            else { waitingQueue.enqueue(p->name); cout << "  " << p->name << " joined the queue (position " << waitingQueue.size() << ").\n"; }
        } else if (ch == 2) {
            string nxt;
            if (waitingQueue.peek(nxt)) cout << "  Next player: " << nxt << "\n";
            else cout << "  The queue is empty.\n";
        } else {
            if (waitingQueue.size() < 2) { cout << "  [Error] Need at least 2 players in the queue.\n"; continue; }
            string n1, n2;
            waitingQueue.dequeue(n1);
            waitingQueue.dequeue(n2);
            cout << "  Dequeued: " << n1 << " and " << n2 << "\n";
            cout << "  Difficulty: 1=Easy 2=Medium 3=Hard\n";
            int d = readInt("  Choose difficulty: ", 1, 3) - 1;
            int s1, s2;
            playTicTacToe(n1, n2, d, s1, s2);
            int level = 1 * 3 + d;        // Tic-Tac-Toe level vertex
            recordResult(players.search(n1), level, s1);
            recordResult(players.search(n2), level, s2);
        }
        pauseScreen();
    }
}

void categoriesScreen() {
    title("GAME CATEGORIES (Tree view)");
    gameTree.showStructure();
    cout << "\n";
    gameTree.showPreorder();
    gameTree.showInorder();
    gameTree.showPostorder();
    pauseScreen();
}

void levelsMenu() {
    while (true) {
        title("LEVEL MAP (Graph view)");
        levelGraph.displayMap();
        cout << "\n  You are at: " << levelGraph.nameOf(currentLevel) << "\n";
        cout << "    1. Shortest path between two levels (BFS)\n";
        cout << "    2. All levels reachable from a level (DFS)\n";
        cout << "    0. Back\n";
        int ch = readInt("  Choice: ", 0, 2);
        if (ch == 0) return;
        int V = levelGraph.vertexCount();
        if (ch == 1) {
            int a = readInt("  From level number: ", 1, V) - 1;
            int b = readInt("  To level number  : ", 1, V) - 1;
            levelGraph.bfsPath(a, b);
        } else {
            int a = readInt("  Start level number: ", 1, V) - 1;
            levelGraph.dfsReach(a);
        }
        pauseScreen();
    }
}

// ============================================================================
//  DSA DEMO  (scripted demonstrations for the viva)
// ============================================================================
void demoLinkedList() {
    title("DEMO: LINKED LIST");
    PlayerList demo;
    cout << "  insert(\"Ali\"), insert(\"Sara\"), insert(\"Hina\")\n";
    demo.insert("Ali"); demo.insert("Sara"); demo.insert("Hina");
    demo.display();
    cout << "\n  search(\"sara\")  -> " << (demo.search("sara") ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  search(\"Zain\")  -> " << (demo.search("Zain") ? "FOUND" : "NOT FOUND") << "\n";
    cout << "\n  remove(\"Ali\")   -> " << (demo.remove("Ali") ? "deleted" : "not found") << "\n";
    demo.display();
}

void demoQueue() {
    title("DEMO: QUEUE (FIFO)");
    WaitingQueue q;
    string out;
    cout << "  enqueue Ali, Sara, Hina\n";
    q.enqueue("Ali"); q.enqueue("Sara"); q.enqueue("Hina");
    q.display();
    q.peek(out);    cout << "  peek()    -> " << out << "\n";
    q.dequeue(out); cout << "  dequeue() -> " << out << "\n";
    q.display();
}

void demoStack() {
    title("DEMO: STACK (LIFO)");
    MoveStack s;
    Move m;
    Move moves[3] = { {0, 0, 'X'}, {1, 1, 'O'}, {2, 2, 'X'} };
    for (int i = 0; i < 3; i++) {
        s.push(moves[i]);
        cout << "  push " << moves[i].symbol << "(" << moves[i].row + 1 << "," << moves[i].col + 1 << ")\n";
    }
    s.display();
    s.peek(m); cout << "  peek() -> " << m.symbol << "(" << m.row + 1 << "," << m.col + 1 << ")\n";
    s.pop(m);  cout << "  pop()  -> " << m.symbol << "(" << m.row + 1 << "," << m.col + 1 << ")\n";
    s.display();
}

void demoTree() {
    title("DEMO: TREE");
    gameTree.showStructure();
    cout << "\n";
    gameTree.showPreorder();
    gameTree.showInorder();
    gameTree.showPostorder();
}

void demoGraph() {
    title("DEMO: GRAPH");
    levelGraph.displayMap();
    cout << "\n";
    levelGraph.bfsPath(0, 8);
    levelGraph.dfsReach(0);
}

void demoMenu() {
    while (true) {
        title("DSA DEMO SCREEN");
        cout << "    1. Linked List  (insert / search / delete)\n";
        cout << "    2. Queue        (enqueue / dequeue / peek)\n";
        cout << "    3. Stack        (push / pop / peek)\n";
        cout << "    4. Tree         (preorder / inorder / postorder)\n";
        cout << "    5. Graph        (BFS / DFS)\n";
        cout << "    6. Run all\n";
        cout << "    0. Back\n";
        int ch = readInt("  Choice: ", 0, 6);
        if (ch == 0) return;
        if (ch == 1 || ch == 6) demoLinkedList();
        if (ch == 2 || ch == 6) demoQueue();
        if (ch == 3 || ch == 6) demoStack();
        if (ch == 4 || ch == 6) demoTree();
        if (ch == 5 || ch == 6) demoGraph();
        pauseScreen();
    }
}

// ============================================================================
//  MAIN
// ============================================================================
int main() {
    srand((unsigned)time(NULL));
    buildWorld();
    welcomeScreen();

    while (true) {
        title("MAIN MENU");
        cout << "    1. Register\n";
        cout << "    2. Play\n";
        cout << "    3. Leaderboard\n";
        cout << "    4. History\n";
        cout << "    5. Queue\n";
        cout << "    6. Categories\n";
        cout << "    7. Levels\n";
        cout << "    8. DSA Demo\n";
        cout << "    0. Exit\n";
        int ch = readInt("  Choice: ", 0, 8);
        switch (ch) {
            case 1: registerPlayer();   break;
            case 2: playMenu();         break;
            case 3: leaderboardScreen();break;
            case 4: historyMenu();      break;
            case 5: queueMenu();        break;
            case 6: categoriesScreen(); break;
            case 7: levelsMenu();       break;
            case 8: demoMenu();         break;
            case 0:
                cout << "\n  Thanks for playing Retro Arcade Hub. Goodbye!\n";
                return 0;
        }
    }
}
