/*
============================================================================================
   Materia: Laboratorio de Programación (LPR) — 5.° año
   Institución: E.E.S.T. N.° 1 "Eduardo Ader" — Vicente López
   Archivo: src/main.cpp
   Actividad 8: Introducción a POO — Juego de naves en consola (class Nave)
   Docentes: Prof. York Elías Mansilla Muñoz y Prof. Yamil Ganduglia
   Estudiante: Mateo Roberts
   Versión: 1.0.0
============================================================================================
*/

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

// ---------------------------------------------------------------------------
// Constantes del juego
// ---------------------------------------------------------------------------
const int ANCHO = 20;              // columnas del campo de batalla
const int ALTO = 12;               // filas del campo de batalla
const int MAX_BALAS = 10;          // balas simultáneas permitidas
const int MAX_ASTEROIDES = 10;     // asteroides simultáneos permitidos
const int VIDAS_INICIALES = 3;
const int ESCUDO_MAX = 3;          // impactos que absorbe un escudo completo
const int PUNTOS_POR_ASTEROIDE = 10;
const int PUNTOS_VICTORIA = 100;

// ---------------------------------------------------------------------------
// struct: agrupa datos simples. Sus miembros son públicos por defecto.
// Se usa para balas y asteroides, que no necesitan invariantes complejas.
// ---------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------
// class: sus miembros son privados por defecto. La nave protege su estado y
// solo permite modificarlo mediante métodos públicos que validan la operación.
// ---------------------------------------------------------------------------
class Nave
{
private:
    string nombre;   // nombre y apellido del piloto
    int x, y;        // posición en el campo de batalla
    int vidas;       // vidas restantes
    int score;       // puntaje acumulado
    int escudo;      // cargas de escudo disponibles

public:
    // Constructor: se ejecuta al crear el objeto e inicializa todos los
    // atributos con valores válidos. Corrige posiciones y vidas fuera de rango.
    Nave(const string &_nombre, int _x, int _y, int _vidas)
        : nombre(_nombre), x(_x), y(_y), vidas(_vidas), score(0), escudo(0)
    {
        if (x < 0)
            x = 0;
        if (x > ANCHO - 1)
            x = ANCHO - 1;
        if (y < 0)
            y = 0;
        if (y > ALTO - 1)
            y = ALTO - 1;
        if (vidas < 1)
            vidas = 1;
    }

    // Movimiento horizontal controlado: nunca sale del campo.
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

    // El escudo se recarga al máximo y absorbe los próximos impactos.
    void activarEscudo()
    {
        escudo = ESCUDO_MAX;
    }

    // Devuelve true si el escudo absorbió el impacto; false si descontó vida.
    bool recibirImpacto()
    {
        if (escudo > 0)
        {
            escudo--;
            return true;
        }
        if (vidas > 0)
            vidas--;
        return false;
    }

    // El puntaje solo admite valores positivos, igual que la consigna.
    void incrementarScore(int puntos = PUNTOS_POR_ASTEROIDE)
    {
        if (puntos > 0)
            score += puntos;
    }

    // Acceso de solo lectura al estado interno (getters).
    const string &getNombre() const { return nombre; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getVidas() const { return vidas; }
    int getScore() const { return score; }
    int getEscudo() const { return escudo; }
    bool estaViva() const { return vidas > 0; }
};

// ---------------------------------------------------------------------------
// Funciones auxiliares del juego
// ---------------------------------------------------------------------------

// Pide el nombre del piloto. Es el mecanismo anti-copia de la actividad:
// la captura de pantalla debe mostrar el nombre y apellido del estudiante.
string pedirNombrePiloto()
{
    string nombre;
    cout << "Ingrese nombre y apellido del piloto: ";
    if (!getline(cin, nombre))
        nombre = "Cadete";
    if (!nombre.empty() && nombre[nombre.size() - 1] == '\r')
        nombre.erase(nombre.size() - 1);
    if (nombre.empty())
        nombre = "Cadete";
    return nombre;
}

// Dibuja el campo de batalla y el HUD.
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
    cout << " ESCUDO: [";
    for (int i = 0; i < ESCUDO_MAX; i++)
        cout << (i < nave.getEscudo() ? '#' : '.');
    cout << "]  (Meta: " << PUNTOS_VICTORIA << " puntos)" << endl;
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

// Crea una bala justo delante de la nave si hay un espacio libre.
void disparar(const Nave &nave, Bala balas[])
{
    int yBala = nave.getY() - 1;
    if (yBala < 0)
        return;

    for (int i = 0; i < MAX_BALAS; i++)
    {
        if (!balas[i].activa)
        {
            balas[i].x = nave.getX();
            balas[i].y = yBala;
            balas[i].activa = true;
            return;
        }
    }
    cout << "[SISTEMA] No hay balas disponibles en este turno." << endl;
}

// Detecta colisiones bala-asteroide y suma puntos por cada impacto.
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

// Crea un asteroide en la fila indicada, en una columna al azar.
void generarAsteroide(Asteroide asts[], int fila = 0)
{
    if (fila < 0)
        fila = 0;
    if (fila > ALTO - 1)
        fila = ALTO - 1;

    for (int i = 0; i < MAX_ASTEROIDES; i++)
    {
        if (!asts[i].activo)
        {
            asts[i].x = rand() % ANCHO;
            asts[i].y = fila;
            asts[i].activo = true;
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Programa principal
// ---------------------------------------------------------------------------
int main(int argc, char *argv[])
{
    if (argc > 1)
        srand(static_cast<unsigned>(atoi(argv[1])));
    else
        srand(static_cast<unsigned>(time(0)));

    cout << "=====================================================" << endl;
    cout << "   SIMULADOR DE COMBATE ESPACIAL - ACTIVIDAD 8" << endl;
    cout << "   Laboratorio de Programacion - 5to ano" << endl;
    cout << "=====================================================" << endl;

    string nombrePiloto = pedirNombrePiloto();

    Nave jugador(nombrePiloto, ANCHO / 2, ALTO - 1, VIDAS_INICIALES);
    Bala balas[MAX_BALAS] = {};
    Asteroide asteroides[MAX_ASTEROIDES] = {};

    // Tres asteroides iniciales para que la partida no empiece vacía.
    for (int i = 0; i < 3; i++)
        generarAsteroide(asteroides, 1 + rand() % 3);

    bool gameOver = false;
    int turno = 1;
    string linea;

    cout << "\nComandos: a = izquierda | d = derecha | f = disparar" << endl;
    cout << "          e = activar escudo | x (o Enter) = esperar | q = salir" << endl;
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
        if (comando != 'a' && comando != 'd' && comando != 'f' &&
            comando != 'e' && comando != 'x')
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
        else if (comando == 'e')
        {
            jugador.activarEscudo();
            cout << "[EVENTO] Escudo activado: " << jugador.getEscudo()
                 << " cargas disponibles." << endl;
        }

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

        // 3. Los asteroides avanzan hacia abajo y se detectan impactos
        int impactos = 0;
        int absorbidos = 0;
        for (int i = 0; i < MAX_ASTEROIDES; i++)
        {
            if (asteroides[i].activo)
            {
                asteroides[i].y++;
                if (asteroides[i].y >= ALTO)
                    asteroides[i].activo = false; // salió del campo
                else if (asteroides[i].y == jugador.getY() &&
                         asteroides[i].x == jugador.getX())
                {
                    asteroides[i].activo = false;
                    bool absorbido = jugador.recibirImpacto();
                    impactos++;
                    if (absorbido)
                        absorbidos++;
                }
            }
        }
        destruidos += resolverBalasContraAsteroides(balas, asteroides, jugador);

        // 4. Puede aparecer un asteroide nuevo; la probabilidad crece con el puntaje.
        int probabilidad = 35 + (jugador.getScore() / PUNTOS_POR_ASTEROIDE) * 2;
        if (probabilidad > 60)
            probabilidad = 60;
        if (rand() % 100 < probabilidad)
            generarAsteroide(asteroides);

        // 5. Mensajes de eventos del turno
        if (destruidos > 0)
            cout << "[EVENTO] Asteroides destruidos: " << destruidos
                 << " (+" << destruidos * PUNTOS_POR_ASTEROIDE << " puntos)" << endl;
        if (impactos > 0)
        {
            if (absorbidos > 0)
                cout << "[EVENTO] El escudo absorvio " << absorbidos
                     << " impacto(s). Cargas restantes: " << jugador.getEscudo() << endl;
            int directos = impactos - absorbidos;
            if (directos > 0)
                cout << "[EVENTO] Impacto directo: perdiste " << directos << " vida(s)." << endl;
        }

        // 6. Condiciones de fin de partida
        if (jugador.getScore() >= PUNTOS_VICTORIA)
        {
            dibujar(jugador, balas, asteroides, turno);
            cout << "\n[SISTEMA] VICTORIA, piloto " << jugador.getNombre()
                 << ". Puntaje final: " << jugador.getScore() << endl;
            gameOver = true;
        }
        else if (!jugador.estaViva())
        {
            dibujar(jugador, balas, asteroides, turno);
            cout << "\n[SISTEMA] GAME OVER, piloto " << jugador.getNombre()
                 << ". Puntaje final: " << jugador.getScore() << endl;
            gameOver = true;
        }

        turno++;
    }

    cout << "=====================================================" << endl;
    cout << " Piloto: " << jugador.getNombre()
         << " | Puntaje: " << jugador.getScore()
         << " | Vidas: " << jugador.getVidas() << endl;
    cout << " Gracias por jugar. Fin del programa." << endl;
    cout << "=====================================================" << endl;
    return 0;
}
