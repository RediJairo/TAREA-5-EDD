#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

// Funcion para imprimir el estado actual del arreglo
void mostrar(vector<int> arr) {
    for (int x : arr) cout << setw(4) << x;
    cout << endl;
}

// --- 1. QUICK SORT (Visualizando el Pivote) ---
int particion(vector<int>& arr, int bajo, int alto) {
    int pivote = arr[alto];
    cout << "   > Usando pivote: " << pivote << endl;
    int i = (bajo - 1);
    for (int j = bajo; j < alto; j++) {
        if (arr[j] < pivote) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[alto]);
    return (i + 1);
}

void quickSort(vector<int>& arr, int bajo, int alto) {
    if (bajo < alto) {
        int pi = particion(arr, bajo, alto);
        mostrar(arr);
        quickSort(arr, bajo, pi - 1);
        quickSort(arr, pi + 1, alto);
    }
}

// --- 2. HEAP SORT (Visualizando la extraccion del Maximo) ---
void heapify(vector<int>& arr, int n, int i) {
    int largo = i;
    int izq = 2 * i + 1;
    int der = 2 * i + 2;
    if (izq < n && arr[izq] > arr[largo]) largo = izq;
    if (der < n && arr[der] > arr[largo]) largo = der;
    if (largo != i) {
        swap(arr[i], arr[largo]);
        heapify(arr, n, largo);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    cout << "   > Monticulo construido (el mayor esa arriba)." << endl;
    for (int i = n - 1; i > 0; i--) {
        cout << "   > Sacando el " << arr[0] << " al final: ";
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
        mostrar(arr);
    }
}

// --- 3. COUNTING SORT (Visualizando el Conteo) ---
void countingSort(vector<int>& arr) {
    int max = *max_element(arr.begin(), arr.end());
    vector<int> conteo(max + 1, 0);
    
    for (int x : arr) conteo[x]++;
    
    cout << "   > Tabla de frecuencias (Valor: Cantidad):" << endl;
    for(int i=0; i<=max; i++) {
        if(conteo[i] > 0) cout << "     [" << i << "]: " << conteo[i] << " veces" << endl;
    }

    int index = 0;
    for (int i = 0; i <= max; i++) {
        while (conteo[i]-- > 0) arr[index++] = i;
    }
}

// --- 4. RADIX SORT (Visualizando posicion por posicion) ---
void radixSort(vector<int>& arr) {
    int m = *max_element(arr.begin(), arr.end());
    for (int exp = 1; m / exp > 0; exp *= 10) {
        cout << "   > Ordenando por el digito de la posicion " << exp << ":" << endl;
        
        // (Lógica de conteo interna para Radix)
        vector<int> salida(arr.size());
        int count[10] = {0};
        for (int i = 0; i < arr.size(); i++) count[(arr[i] / exp) % 10]++;
        for (int i = 1; i < 10; i++) count[i] += count[i - 1];
        for (int i = arr.size() - 1; i >= 0; i--) {
            salida[count[(arr[i] / exp) % 10] - 1] = arr[i];
            count[(arr[i] / exp) % 10]--;
        }
        for (int i = 0; i < arr.size(); i++) arr[i] = salida[i];
        
        mostrar(arr);
    }
}

int main() {
    vector<int> original = {170, 45, 90, 2, 24};
    vector<int> datos;

    cout << "--- DEMOSTRACION DE ALGORITMOS ---" << endl;
    
    cout << "\n1. QUICK SORT (Divide y Venceras)" << endl;
    datos = original; mostrar(datos);
    quickSort(datos, 0, datos.size() - 1);

    cout << "\n2. HEAP SORT (Estructura de Arbol)" << endl;
    datos = original; mostrar(datos);
    heapSort(datos);

    cout << "\n3. COUNTING SORT (Conteo de frecuencias)" << endl;
    datos = original; mostrar(datos);
    countingSort(datos);
    mostrar(datos);

    cout << "\n4. RADIX SORT (Por posiciones: Unidades, Decenas...)" << endl;
    datos = original; mostrar(datos);
    radixSort(datos);

    cout << "\nPresiona Enter para salir...";
    cin.get();
    return 0;
}

