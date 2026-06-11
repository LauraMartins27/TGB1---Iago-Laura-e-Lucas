// Grupo: Iago Motta, Laura Martins e Lucas Cardoso

#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <stack>
#include <random>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

// ---------- CONFIGURAÇÃO ----------
const int MEASURE_RUNS = 10;         // número de execuções por caso
static std::mt19937 rng;             // gerador de números (inicializado em main)

// ---------- TEMPO ----------
long long tempoNano() {
    auto agora = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(agora.time_since_epoch()).count();
}

// ---------- AUX ----------
void troca(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

// ---------- SORTS ----------
void bubbleSort(vector<int>& v) {
    size_t n = v.size();
    for (size_t i = 0; i + 1 < n; ++i)
        for (size_t j = 0; j + 1 < n - i; ++j)
            if (v[j] > v[j + 1])
                troca(v[j], v[j + 1]);
}

void insertionSort(vector<int>& v) {
    size_t n = v.size();
    for (size_t i = 1; i < n; ++i) {
        int key = v[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && v[j] > key) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = key;
    }
}

void selectionSort(vector<int>& v) {
    size_t n = v.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t min = i;
        for (size_t j = i + 1; j < n; ++j)
            if (v[j] < v[min]) min = j;
        troca(v[min], v[i]);
    }
}

// MERGE (iterativo bottom-up)
void mergeRange(vector<int>& v, size_t l, size_t m, size_t r) {
    size_t n1 = (m >= l) ? (m - l + 1) : 0;
    size_t n2 = (r >= m + 1) ? (r - m) : 0;
    vector<int> L(n1), R(n2);

    for (size_t i = 0; i < n1; ++i) L[i] = v[l + i];
    for (size_t j = 0; j < n2; ++j) R[j] = v[m + 1 + j];

    size_t i = 0, j = 0;
    size_t k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void mergeWrapper(vector<int>& v) {
    size_t n = v.size();
    if (n < 2) return;
    for (size_t sz = 1; sz < n; sz *= 2) {
        for (size_t left = 0; left < n; left += 2 * sz) {
            size_t mid = std::min(left + sz - 1, n - 1);
            size_t right = std::min(left + 2 * sz - 1, n - 1);
            if (mid < right)
                mergeRange(v, left, mid, right);
        }
    }
}

// QUICK (iterativo, pivô aleatório)
size_t partition(vector<int>& v, size_t l, size_t r) {
    int pivot = v[r];
    size_t i = l;
    for (size_t j = l; j < r; ++j) {
        if (v[j] < pivot) {
            troca(v[i], v[j]);
            ++i;
        }
    }
    troca(v[i], v[r]);
    return i;
}

void quickWrapper(vector<int>& v) {
    if (v.empty()) return;
    stack<pair<size_t, size_t>> st;
    st.push({0, v.size() - 1});
    while (!st.empty()) {
        auto range = st.top(); st.pop();
        size_t l = range.first;
        size_t r = range.second;
        if (l >= r) continue;
        std::uniform_int_distribution<size_t> dist(l, r);
        size_t pivotIndex = dist(rng);
        troca(v[pivotIndex], v[r]);
        size_t pi = partition(v, l, r);
        if (pi > 0 && l < pi) st.push({l, pi - 1});
        if (pi + 1 <= r) st.push({pi + 1, r});
    }
}

// HEAP (heapify iterativo)
void heapify_iterative(vector<int>& v, int n, int i) {
    while (true) {
        int maior = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && v[l] > v[maior]) maior = l;
        if (r < n && v[r] > v[maior]) maior = r;
        if (maior != i) {
            troca(v[i], v[maior]);
            i = maior;
        } else break;
    }
}

void heapSort(vector<int>& v) {
    int n = static_cast<int>(v.size());
    if (n < 2) return;
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify_iterative(v, n, i);
    for (int i = n - 1; i > 0; --i) {
        troca(v[0], v[i]);
        heapify_iterative(v, i, 0);
    }
}

// SHELL
void shellSort(vector<int>& v) {
    int n = static_cast<int>(v.size());
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            int temp = v[i];
            int j = i;
            while (j >= gap && v[j - gap] > temp) {
                v[j] = v[j - gap];
                j -= gap;
            }
            v[j] = temp;
        }
    }
}

// ---------- ESTATÍSTICA ----------
double media(const vector<long long>& v) {
    double s = 0;
    for (auto x : v) s += x;
    return s / v.size();
}

double variancia(const vector<long long>& v, double m) {
    double s = 0;
    for (auto x : v) {
        double d = x - m;
        s += d * d;
    }
    return s / (v.size() - 1);
}

double desvio(double var) {
    return sqrt(var);
}

double mediaFinal(const vector<long long>& v) {
    double m = media(v);
    double var = variancia(v, m);
    double dp = desvio(var);
    double soma = 0;
    int count = 0;
    for (auto x : v) {
        if (x >= m - dp && x <= m + dp) {
            soma += x;
            ++count;
        }
    }
    if (count == 0) return m;
    return soma / count;
}

// ---------- MEDIÇÃO ----------
long long medir(void (*sort)(vector<int>&), const vector<int>& arr) {
    vector<int> copia = arr;
    long long ini = tempoNano();
    sort(copia);
    long long fim = tempoNano();
    return fim - ini;
}

double executar(void (*sort)(vector<int>&), const vector<int>& arr) {
    vector<long long> tempos(MEASURE_RUNS);
    for (int i = 0; i < MEASURE_RUNS; ++i) tempos[i] = medir(sort, arr);
    return mediaFinal(tempos);
}

// ---------- CENÁRIOS ----------
void gerar(vector<int>& v, int tipo) {
    size_t n = v.size();
    for (size_t i = 0; i < n; ++i) v[i] = static_cast<int>(i + 1);
    if (tipo == 2) {
        for (size_t i = 0; i < n / 2; ++i) troca(v[i], v[n - 1 - i]);
    } else if (tipo == 3) {
        std::shuffle(v.begin(), v.end(), rng);
    } else if (tipo == 4) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(n) - 1);
        for (size_t i = 0; i < n; ++i) v[i] = dist(rng);
    }
}

// ---------- SAÍDA (MD ÚNICO) ----------
string formatTime(double t) {
    long long val = static_cast<long long>(t + 0.5);
    return to_string(val);
}

void writeMDTableHeader(ofstream& f) {
    f << "| n | Bubble | Insertion | Selection | Merge | Quick | Heap | Shell |\n";
    f << "|---:|:------:|:---------:|:---------:|:-----:|:-----:|:----:|:-----:|\n";
}

// ---------- TABELA (escreve no console e no único arquivo MD) ----------
void tabela(const string& nome, const vector<int>& tamanhos, int tipo, ofstream& md) {
    cout << "\n" << nome << "\n";
    cout << "---------------------------------------------------------------------------------------------------------------------\n";
    cout << "| " << setw(8) << "n"
        << " | " << setw(12) << "Bubble"
        << " | " << setw(12) << "Insertion"
        << " | " << setw(12) << "Selection"
        << " | " << setw(12) << "Merge"
        << " | " << setw(12) << "Quick"
        << " | " << setw(12) << "Heap"
        << " | " << setw(12) << "Shell" << " |\n";
    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    // cabeçalho da seção no MD
    md << "## " << nome << "\n\n";
    writeMDTableHeader(md);

    for (int n : tamanhos) {
        vector<int> v(static_cast<size_t>(n));
        gerar(v, tipo);

        double b = executar(bubbleSort, v);
        double ins = executar(insertionSort, v);
        double sel = executar(selectionSort, v);
        double m = executar(mergeWrapper, v);
        double q = executar(quickWrapper, v);
        double h = executar(heapSort, v);
        double sh = executar(shellSort, v);

        cout << "| " << setw(8) << n
            << " | " << setw(12) << fixed << setprecision(0) << static_cast<long long>(b + 0.5)
            << " | " << setw(12) << static_cast<long long>(ins + 0.5)
            << " | " << setw(12) << static_cast<long long>(sel + 0.5)
            << " | " << setw(12) << static_cast<long long>(m + 0.5)
            << " | " << setw(12) << static_cast<long long>(q + 0.5)
            << " | " << setw(12) << static_cast<long long>(h + 0.5)
            << " | " << setw(12) << static_cast<long long>(sh + 0.5) << " |\n";
        cout.unsetf(ios::fixed);

        // escrever Markdown (uma linha por n)
        md << "| " << n << " | "
           << formatTime(b) << " | "
           << formatTime(ins) << " | "
           << formatTime(sel) << " | "
           << formatTime(m) << " | "
           << formatTime(q) << " | "
           << formatTime(h) << " | "
           << formatTime(sh) << " |\n";
    }

    cout << "---------------------------------------------------------------------------------------------------------------------\n\n";
    md << "\n"; // separador entre seções
}

// ---------- MAIN ----------
int main(int argc, char* argv[]) {
    // inicializa RNG: seed fixa se fornecida, caso contrário usa tempo
    if (argc >= 2) {
        unsigned int seed = static_cast<unsigned int>(stoul(argv[1]));
        rng.seed(seed);
        cout << "Usando seed fixa: " << seed << "\n";
    } else {
        unsigned int seed = static_cast<unsigned int>(time(nullptr));
        rng.seed(seed);
        cout << "Usando seed por tempo: " << seed << "\n";
    }

    // tamanhos sugeridos (pode ajustar)
    vector<int> tamanhos = { 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384};

    // abre único arquivo Markdown para todos os cenários
    string outName = "resultados_todos_cenarios.md";
    ofstream md(outName);
    if (!md.is_open()) {
        cerr << "Erro ao abrir arquivo de saída: " << outName << "\n";
        return 1;
    }

    // cabeçalho do arquivo combinado
    md << "# Resultados Combinados dos Cenários\n\n";
    md << "Este arquivo contém os resultados (tempos em nanosegundos) para todos os cenários testados.\n\n";

    tabela("Cenario 1 - Crescente", tamanhos, 1, md);
    tabela("Cenario 2 - Decrescente", tamanhos, 2, md);
    tabela("Cenario 3 - Aleatorio sem repeticao", tamanhos, 3, md);
    tabela("Cenario 4 - Aleatorio com repeticao", tamanhos, 4, md);

    md.close();

    cout << "Execucao concluida.\n";
    cout << "Resultados gravados em: " << outName << "\n";

    return 0;
}