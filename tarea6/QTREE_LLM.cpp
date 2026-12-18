#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

const int MAXN = 20005; // Hasta 10,000 nodos + 9,999 nodos de arista
const int NEG_INF = -2000000000;

struct LinkCutTree {
    int ch[MAXN][2], p[MAXN];
    int val[MAXN], mx[MAXN];
    bool rev[MAXN];
    int stk[MAXN];

    void init(int total_nodes) {
        for (int i = 0; i <= total_nodes; ++i) {
            ch[i][0] = ch[i][1] = p[i] = 0;
            val[i] = mx[i] = NEG_INF;
            rev[i] = false;
        }
    }

    bool is_root(int x) {
        return ch[p[x]][0] != x && ch[p[x]][1] != x;
    }

    void pull(int x) {
        mx[x] = max({val[x], mx[ch[x][0]], mx[ch[x][1]]});
    }

    void push(int x) {
        if (rev[x]) {
            swap(ch[x][0], ch[x][1]);
            if (ch[x][0]) rev[ch[x][0]] ^= 1;
            if (ch[x][1]) rev[ch[x][1]] ^= 1;
            rev[x] = false;
        }
    }

    void rotate(int x) {
        int y = p[x], z = p[y];
        int k = (ch[y][1] == x);
        if (!is_root(y)) {
            ch[z][ch[z][1] == y] = x;
        }
        p[x] = z;
        ch[y][k] = ch[x][k ^ 1];
        if (ch[x][k ^ 1]) p[ch[x][k ^ 1]] = y;
        ch[x][k ^ 1] = y;
        p[y] = x;
        pull(y);
        pull(x);
    }

    void splay(int x) {
        int top = 0;
        int y = x;
        stk[top++] = y;
        while (!is_root(y)) {
            y = p[y];
            stk[top++] = y;
        }
        while (top > 0) {
            push(stk[--top]);
        }

        while (!is_root(x)) {
            int y = p[x], z = p[y];
            if (!is_root(y)) {
                if ((ch[y][1] == x) == (ch[z][1] == y)) {
                    rotate(y);
                } else {
                    rotate(x);
                }
            }
            rotate(x);
        }
    }

    void access(int x) {
        int last = 0;
        for (int y = x; y; y = p[y]) {
            splay(y);
            ch[y][1] = last;
            pull(y);
            last = y;
        }
        splay(x);
    }

    void make_root(int x) {
        access(x);
        rev[x] ^= 1;
        push(x);
    }

    void link(int u, int v) {
        make_root(u);
        p[u] = v;
    }

    void update(int x, int new_val) {
        access(x);
        val[x] = new_val;
        pull(x);
    }

    int query(int u, int v) {
        if (u == v) return 0;
        make_root(u);
        access(v);
        return mx[v];
    }
} lct;

void solve() {
    int n;
    if (!(cin >> n)) return;

    lct.init(2 * n);

    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        int edge_node = n + i;
        lct.val[edge_node] = lct.mx[edge_node] = w;
        lct.link(u, edge_node);
        lct.link(edge_node, v);
    }

    string cmd;
    while (cin >> cmd && cmd[0] != 'D') {
        if (cmd[0] == 'Q') {
            int a, b;
            cin >> a >> b;
            cout << lct.query(a, b) << '\n';
        } else if (cmd[0] == 'C') {
            int idx, ti;
            cin >> idx >> ti;
            lct.update(n + idx, ti);
        }
    }
}

int main() {

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}