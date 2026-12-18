#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Arista {
    int destino;
    int peso;
};

int n, pos_actual;
vector<vector<Arista>> grafo;
vector<int> padre, profundidad, hijo_pesado, cabeza, pos, valor_nodo;
vector<int> seg_tree;

// Primer DFS: calcula padre, profundidad, tamano de subarbol e hijo pesado.
// Tambien baja el peso de cada arista hacia su nodo hijo.
int dfs_tamano(int u, int p) {
    padre[u] = p;
    profundidad[u] = (p == 0) ? 0 : profundidad[p] + 1;

    int tamano = 1;
    int max_subarbol = 0;

    for (const Arista& arista : grafo[u]) {
        int v = arista.destino;
        if (v == p) continue;

        valor_nodo[v] = arista.peso;
        int sub = dfs_tamano(v, u);
        tamano += sub;

        if (sub > max_subarbol) {
            max_subarbol = sub;
            hijo_pesado[u] = v;
        }
    }

    return tamano;
}

// Segundo DFS: descompone el arbol en cadenas pesadas asignando posiciones contiguas.
void dfs_cadenas(int u, int cab) {
    cabeza[u] = cab;
    pos[u] = pos_actual;
    pos_actual++;

    seg_tree[n + pos[u]] = valor_nodo[u];

    if (hijo_pesado[u] != -1) {
        dfs_cadenas(hijo_pesado[u], cab);
    }

    for (const Arista& arista : grafo[u]) {
        int v = arista.destino;
        if (v != padre[u] && v != hijo_pesado[u]) {
            dfs_cadenas(v, v);
        }
    }
}

// Construye el Segment Tree iterativo de abajo hacia arriba
void construir_seg_tree() {
    for (int i = n - 1; i > 0; i--) {
        seg_tree[i] = max(seg_tree[2 * i], seg_tree[2 * i + 1]);
    }
}

// Actualiza el valor en la posicion idx del Segment Tree
void actualizar_seg_tree(int idx, int nuevo_valor) {
    idx += n;
    seg_tree[idx] = nuevo_valor;

    while (idx > 1) {
        idx /= 2;
        seg_tree[idx] = max(seg_tree[2 * idx], seg_tree[2 * idx + 1]);
    }
}

// Consulta el maximo en el rango inclusivo [izq, der]
int consultar_seg_tree(int izq, int der) {
    int respuesta = INT_MIN;
    izq += n;
    der += n + 1; // Se trabaja como rango [izq, der)

    while (izq < der) {
        if (izq % 2 == 1) {
            respuesta = max(respuesta, seg_tree[izq]);
            izq++;
        }
        if (der % 2 == 1) {
            der--;
            respuesta = max(respuesta, seg_tree[der]);
        }
        izq /= 2;
        der /= 2;
    }

    return respuesta;
}

// Devuelve el maximo peso de arista en el camino entre los nodos a y b
int consultar_camino(int a, int b) {
    if (a == b) return 0;

    int respuesta = INT_MIN;

    // Subimos por las cadenas pesadas hasta que ambos nodos esten en la misma cadena
    while (cabeza[a] != cabeza[b]) {
        if (profundidad[cabeza[a]] < profundidad[cabeza[b]]) {
            swap(a, b);
        }
        respuesta = max(respuesta, consultar_seg_tree(pos[cabeza[a]], pos[a]));
        a = padre[cabeza[a]];
    }

    // Ya en la misma cadena, el de menor profundidad es el LCA.
    // Se excluye pos[a] porque guarda la arista que sube desde el LCA hacia su padre.
    if (a != b) {
        if (profundidad[a] > profundidad[b]) {
            swap(a, b);
        }
        respuesta = max(respuesta, consultar_seg_tree(pos[a] + 1, pos[b]));
    }

    return respuesta;
}

void resolver_caso() {
    if (!(cin >> n)) return;

    grafo.assign(n + 1, vector<Arista>());
    padre.assign(n + 1, 0);
    profundidad.assign(n + 1, 0);
    hijo_pesado.assign(n + 1, -1);
    cabeza.assign(n + 1, 0);
    pos.assign(n + 1, 0);
    valor_nodo.assign(n + 1, 0);
    seg_tree.assign(2 * n, 0);

    // Guardamos los extremos de cada arista para ubicarla rapido en los CHANGE
    vector<int> arista_u(n), arista_v(n);
    for (int i = 1; i < n; i++) {
        int u, v, peso;
        cin >> u >> v >> peso;
        grafo[u].push_back({v, peso});
        grafo[v].push_back({u, peso});
        arista_u[i] = u;
        arista_v[i] = v;
    }

    pos_actual = 0;
    dfs_tamano(1, 0);
    dfs_cadenas(1, 1);
    construir_seg_tree();

    string comando;
    while (cin >> comando && comando != "DONE") {
        if (comando == "QUERY") {
            int a, b;
            cin >> a >> b;
            cout << consultar_camino(a, b) << '\n';
        } else if (comando == "CHANGE") {
            int indice, nuevo_peso;
            cin >> indice >> nuevo_peso;

            // El peso de la arista siempre esta guardado en el nodo mas profundo (el hijo)
            int nodo_hijo;
            if (profundidad[arista_u[indice]] > profundidad[arista_v[indice]]) {
                nodo_hijo = arista_u[indice];
            } else {
                nodo_hijo = arista_v[indice];
            }

            actualizar_seg_tree(pos[nodo_hijo], nuevo_peso);
        }
    }
}

int main() {

    int casos;
    if (cin >> casos) {
        while (casos--) {
            resolver_caso();
        }
    }

    return 0;
}