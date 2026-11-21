#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>

using namespace std;

const double PI = acos(-1.0);
typedef complex<double> complejo;

// FFT iterativa usando bit-reversal para evitar el gasto de memoria de la recursion
void fft(vector<complejo>& a, bool inversa) {
    int n = a.size();

    // Reordenamiento de bits
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            swap(a[i], a[j]);
        }
    }

    // Calculo por niveles
    for (int tam = 2; tam <= n; tam <<= 1) {
        double angulo = 2 * PI / tam * (inversa ? -1 : 1);
        complejo w_base(cos(angulo), sin(angulo));
        
        for (int i = 0; i < n; i += tam) {
            complejo w(1);
            for (int j = 0; j < tam / 2; j++) {
                complejo u = a[i + j];
                complejo v = a[i + j + tam / 2] * w;
                a[i + j] = u + v;
                a[i + j + tam / 2] = u - v;
                w *= w_base;
            }
        }
    }

    if (inversa) {
        for (int i = 0; i < n; i++) {
            a[i] /= n;
        }
    }
}

vector<long long> multiplicarPolinomios(vector<long long>& a, vector<long long>& b) {
    vector<complejo> fa(a.begin(), a.end());
    vector<complejo> fb(b.begin(), b.end());
    
    // Ajustamos al siguiente tamano que sea potencia de 2
    int n = 1;
    int tamTotal = (int)a.size() + (int)b.size();
    while (n < tamTotal) {
        n <<= 1;
    }
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, true);

    vector<long long> resultado(n);
    for (int i = 0; i < n; i++) {
        resultado[i] = round(fa[i].real());
    }
    return resultado;
}

int main() {

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<long long> p1(n + 1), p2(n + 1);
        for (int i = 0; i <= n; i++) {
            cin >> p1[i];
        }
        for (int i = 0; i <= n; i++) {
            cin >> p2[i];
        }

        vector<long long> res = multiplicarPolinomios(p1, p2);

        for (int i = 0; i <= 2 * n; i++) {
            cout << res[i];
            if (i < 2 * n) cout << " ";
        }
        cout << "\n";
    }

    return 0;
}