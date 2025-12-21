#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

// En este problema, “adyacente” significa cualquiera de las 8 celdas alrededor.
// (arriba, abajo, izquierda, derecha y diagonales)
const int DESP_FILA[8]    = {-1, -1, -1,  0, 0,  1, 1, 1};
const int DESP_COLUMNA[8] = {-1,  0,  1, -1, 1, -1, 0, 1};


// Una posición del mapa: (fila, columna).
// La uso para identificar un rollo 
struct PosicionEnMapa {
    int fila;
    int columna;
};

bool leerMapaDesdeArchivo(const string &nombreArchivo, vector<vector<char>> &mapa)
{
    ifstream fichero(nombreArchivo);
    if (!fichero.is_open()) {
        cerr << "Error: no se pudo abrir el archivo '" << nombreArchivo << "'.\n";
        return false;
    }

    mapa.clear();

    string linea;
    while (getline(fichero, linea)) {
        if (linea.empty()) continue;
        mapa.push_back(vector<char>(linea.begin(), linea.end()));
    }

    fichero.close();

    if (mapa.empty()) {
        cerr << "Error: el archivo está vacío o no tiene el formato esperado.\n";
        return false;
    }

    return true;
}

bool estaDentroDelMapa(const vector<vector<char>> &mapa, int fila, int columna)
{
    if (fila < 0 || fila >= (int)mapa.size()) return false;
    if (columna < 0 || columna >= (int)mapa[fila].size()) return false;
    return true;
}

// Este “grafo” es no dirigido y lo modelamos sobre una cuadrícula:
// - Vértices: cada '@'
// - Aristas: dos '@' están conectados si están en una de las 8 celdas adyacentes

// La idea para este problema es que NO necesito guardar “quién es vecino de quién”,
// solo necesito el grado de cada vértice, es decir, cuántos vecinos tiene.
class GrafoDeRollosConGrados {
private:
    vector<PosicionEnMapa> verticesRollo; // Lista de vértices (@)
    vector<int> gradoPorRollo;            // gradoPorRollo[i] = nº vecinos del vértice i

public:
    GrafoDeRollosConGrados(const vector<vector<char>> &mapa)
    {
        // primero recopilo todos los vértices (todas las posiciones con '@').
        for (int f = 0; f < (int)mapa.size(); f++) {
            for (int c = 0; c < (int)mapa[f].size(); c++) {
                if (mapa[f][c] == '@') {
                    verticesRollo.push_back({f, c});
                }
            }
        }

        // Preparo el vector de grados, al principio pongo todos a 0.
        gradoPorRollo.assign(verticesRollo.size(), 0);

        // Despues para cada rollo, miro sus 8 posiciones adyacentes y cuento cuántos '@' hay.
        for (int i = 0; i < (int)verticesRollo.size(); i++) {

            int filaActual = verticesRollo[i].fila;
            int colActual  = verticesRollo[i].columna;

            int contadorVecinos = 0;

            for (int k = 0; k < 8; k++) {
                int filaVecina = filaActual + DESP_FILA[k];
                int colVecina  = colActual  + DESP_COLUMNA[k];

                if (!estaDentroDelMapa(mapa, filaVecina, colVecina)) continue;

                if (mapa[filaVecina][colVecina] == '@') {
                    contadorVecinos++;
                }
            }

            // Este es el “grado” del vértice i: número de vecinos adyacentes.
            gradoPorRollo[i] = contadorVecinos;
        }
    }

    int numeroDeVertices() const
    {
        return (int)verticesRollo.size();
    }

    // “Grado” del vértice i: número de vecinos adyacentes.
    int gradoDelVertice(int i) const
    {
        return gradoPorRollo[i];
    }
};

// El enunciado dice: accesible si hay MENOS de 4 rollos adyacentes.
// Interpretándolo con grafos; será accesible si grado(v) < 4.
int contarRollosAccesibles(const vector<vector<char>> &mapa)
{
    GrafoDeRollosConGrados grafo(mapa);

    int contadorAccesibles = 0;
    for (int v = 0; v < grafo.numeroDeVertices(); v++) {
        if (grafo.gradoDelVertice(v) < 4) {
            contadorAccesibles++;
        }
    }
    return contadorAccesibles;
}

int main()
{
    vector<vector<char>> mapaDeRollos;

    if (!leerMapaDesdeArchivo("input.txt", mapaDeRollos)) {
        return 1;
    }

    cout << contarRollosAccesibles(mapaDeRollos) << "\n";
    return 0;
}
