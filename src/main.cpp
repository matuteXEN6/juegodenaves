/* Materia: Laboratorio de Programación (LPR)
   Archivo: main.cpp
   Autor: Mateo Roberts
   Actividad 8 - Programación Orientada a Objetos en C++
   Simulador de combate espacial en consola (class Nave)
   Versión: 1.0.0
*/
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

// ---------------------------------------------------------------
// Constantes del juego
// ---------------------------------------------------------------
const int ANCHO = 20;           // columnas del campo de batalla
const int ALTO = 12;            // filas del campo de batalla
const int MAX_BALAS = 10;       // balas simultáneas permitidas
const int MAX_ASTEROIDES = 10;  // asteroides simultáneos permitidos
const int VIDAS_INICIALES = 3;
const int PUNTOS_POR_ASTEROIDE = 10;
const int PUNTOS_VICTORIA = 100;

// ---------------------------------------------------------------
// struct: datos simples, sus miembros son públicos por defecto
// ---------------------------------------------------------------
struct Bala
{
    int x, y;
    bool activa;
};

struct Asteroide
{
    int x, y;
    bool activo;
};

// ---------------------------------------------------------------
// class: sus miembros son privados por defecto (encapsulamiento)
// ---------------------------------------------------------------
class Nave
{
private:
    string nombre;
    int x, y;   // posición en el campo de batalla
    int vidas;  // vidas restantes
    int score;  // puntaje acumulado

public:
    // Constructor: inicializa el objeto con valores válidos
    Nave(string _nombre, int _x, int _y, int _vidas)
        : nombre(_nombre), x(_x), y(_y), vidas(_vidas), score(0)
    {
        if (x < 0)
            x = 0;
        if (x > ANCHO - 1)
            x = ANCHO - 1;
        if (vidas < 1)
            vidas = 1;
    }

    // Métodos controlados: validan antes de modificar el estado
    void moverIzquierda()
    {
        if (x > 0)
            x--;
    }

    void moverDerecha()
    {
        if (x < ANCHO - 1)
            x++;
    }

    void reducirVida()
    {
        if (vidas > 0)
            vidas--;
    }

    void incrementarScore(int puntos = PUNTOS_POR_ASTEROIDE)
    {
        if (puntos > 0)
            score += puntos;
    }

    // Acceso de solo lectura al estado interno
    string getNombre() const { return nombre; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getVidas() const { return vidas; }
    int getScore() const { return score; }
    bool estaViva() const { return vidas > 0; }
};

// ---------------------------------------------------------------
// Funciones del juego
// ---------------------------------------------------------------
void dibujar(const Nave &nave, const Bala balas[], const Asteroide asts[], int turno)
{
    char campo[ALTO][ANCHO];
    for (int f = 0; f < ALTO; f++)
        for (int c = 0; c < ANCHO; c++)
            campo[f][c] = ' ';

    for (int i = 0; i < MAX_ASTEROIDES; i++)
        if (asts[i].activo)
            campo[asts[i].y][asts[i].x] = '*';

    for (int i = 0; i < MAX_BALAS; i++)
        if (balas[i].activa)
            campo[balas[i].y][balas[i].x] = '|';

    campo[nave.getY()][nave.getX()] = 'A';

    cout << "\n=====================================================" << endl;
    cout << " NAVE: " << nave.getNombre()
         << "  VIDAS: " << nave.getVidas()
         << "  PUNTOS: " << nave.getScore()
         << "  TURNO: " << turno << endl;
    cout << "=====================================================" << endl;

    cout << "+";
    for (int c = 0; c < ANCHO; c++)
        cout << "-";
    cout << "+" << endl;

    for (int f = 0; f < ALTO; f++)
    {
        cout << "|";
        for (int c = 0; c < ANCHO; c++)
            cout << campo[f][c];
        cout << "|" << endl;
    }

    cout << "+";
    for (int c = 0; c < ANCHO; c++)
        cout << "-";
    cout << "+" << endl;
}

// Crea una bala justo delante de la nave (si hay lugar disponible)
void disparar(const Nave &nave, Bala balas[])
{
    for (int i = 0; i < MAX_BALAS; i++)
    {
        if (!balas[i].activa)
        {
            balas[i].x = nave.getX();
            balas[i].y = nave.getY() - 1;
            balas[i].activa = true;
            return;
        }
    }
    cout << "[SISTEMA] No hay balas disponibles en este turno." << endl;
}

// Detecta colisiones bala-asteroide; suma puntos por cada asteroide destruido
int resolverBalasContraAsteroides(Bala balas[], Asteroide asts[], Nave &nave)
{
    int destruidos = 0;
    for (int b = 0; b < MAX_BALAS; b++)
    {
        if (!balas[b].activa)
            continue;
        for (int a = 0; a < MAX_ASTEROIDES; a++)
        {
            if (asts[a].activo && asts[a].x == balas[b].x && asts[a].y == balas[b].y)
            {
                balas[b].activa = false;
                asts[a].activo = false;
                nave.incrementarScore();
                destruidos++;
                break;
            }
        }
    }
    return destruidos;
}

// Crea un asteroide nuevo en la fila superior, en una columna al azar
void generarAsteroide(Asteroide asts[])
{
    for (int i = 0; i < MAX_ASTEROIDES; i++)
    {
        if (!asts[i].activo)
        {
            asts[i].x = rand() % ANCHO;
            asts[i].y = 0;
            asts[i].activo = true;
            return;
        }
    }
}

int main(int argc, char *argv[])
{
    // Semilla opcional por línea de comandos (permite repetir una partida)
    if (argc > 1)
        srand(static_cast<unsigned>(atoi(argv[1])));
    else
        srand(static_cast<unsigned>(time(0)));

    Nave jugador("Orion", ANCHO / 2, ALTO - 1, VIDAS_INICIALES);
    Bala balas[MAX_BALAS] = {};
    Asteroide asteroides[MAX_ASTEROIDES] = {};

    bool gameOver = false;
    int turno = 1;
    string linea;

    cout << "=====================================================" << endl;
    cout << "   SIMULADOR DE COMBATE ESPACIAL - Mateo Roberts     " << endl;
    cout << "=====================================================" << endl;
    cout << "Comandos: a = izquierda | d = derecha | f = disparar" << endl;
    cout << "          x (o solo Enter) = esperar | q = salir" << endl;
    cout << "Meta: " << PUNTOS_VICTORIA << " puntos. Cada asteroide destruido suma "
         << PUNTOS_POR_ASTEROIDE << "." << endl;

    while (!gameOver)
    {
        dibujar(jugador, balas, asteroides, turno);
        cout << "Comando: ";

        if (!getline(cin, linea))
        {
            cout << "\n[SISTEMA] Fin de la entrada. Partida terminada." << endl;
            break;
        }

        char comando = linea.empty() ? 'x' : static_cast<char>(tolower(linea[0]));

        if (comando == 'q')
        {
            cout << "[SISTEMA] Saliste de la partida." << endl;
            break;
        }
        if (comando != 'a' && comando != 'd' && comando != 'f' && comando != 'x')
        {
            cout << "[ERROR] Comando no valido. El turno no avanza." << endl;
            continue;
        }

        // 1. Acción del jugador
        if (comando == 'a')
            jugador.moverIzquierda();
        else if (comando == 'd')
            jugador.moverDerecha();
        else if (comando == 'f')
            disparar(jugador, balas);

        int destruidos = 0;
        destruidos += resolverBalasContraAsteroides(balas, asteroides, jugador);

        // 2. Las balas avanzan hacia arriba
        for (int i = 0; i < MAX_BALAS; i++)
        {
            if (balas[i].activa)
            {
                balas[i].y--;
                if (balas[i].y < 0)
                    balas[i].activa = false;
            }
        }
        destruidos += resolverBalasContraAsteroides(balas, asteroides, jugador);

        // 3. Los asteroides avanzan hacia abajo
        bool impacto = false;
        for (int i = 0; i < MAX_ASTEROIDES; i++)
        {
            if (asteroides[i].activo)
            {
                asteroides[i].y++;
                if (asteroides[i].y >= ALTO)
                    asteroides[i].activo = false; // salió del campo
                else if (asteroides[i].y == jugador.getY() && asteroides[i].x == jugador.getX())
                {
                    asteroides[i].activo = false;
                    jugador.reducirVida();
                    impacto = true;
                }
            }
        }
        destruidos += resolverBalasContraAsteroides(balas, asteroides, jugador);

        // 4. Puede aparecer un asteroide nuevo (40 % de probabilidad)
        if (rand() % 100 < 40)
            generarAsteroide(asteroides);

        if (destruidos > 0)
            cout << "[EVENTO] Asteroides destruidos: " << destruidos
                 << " (+" << destruidos * PUNTOS_POR_ASTEROIDE << " puntos)" << endl;
        if (impacto)
            cout << "[EVENTO] Impacto! Perdiste una vida." << endl;

        // 5. Condiciones de fin de partida
        if (!jugador.estaViva())
        {
            dibujar(jugador, balas, asteroides, turno);
            cout << "\n[SISTEMA] GAME OVER. Puntaje final: " << jugador.getScore() << endl;
            gameOver = true;
        }
        else if (jugador.getScore() >= PUNTOS_VICTORIA)
        {
            dibujar(jugador, balas, asteroides, turno);
            cout << "\n[SISTEMA] VICTORIA! Puntaje final: " << jugador.getScore() << endl;
            gameOver = true;
        }

        turno++;
    }

    cout << "=====================================================" << endl;
    return 0;
}
