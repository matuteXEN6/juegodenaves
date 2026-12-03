# EEST1_LPR2026_ACT08_G03

Actividad 8 de Laboratorio de Programación (LPR), 5.° año 3.° A-B, E.E.S.T. N.° 1
"Eduardo Ader", Vicente López (2026): **Programación Orientada a Objetos (POO) en C++,
simulador de combate espacial en consola (`class Nave`)**.

- **Autor:** Mateo Roberts
- **Docentes:** York Elías Mansilla Muñoz y Yamil Ganduglia
- **Versión:** 1.0.0

## Descripción

Juego por turnos en consola. El jugador controla una nave (`class Nave`) que debe destruir
asteroides disparando balas. Cada asteroide destruido suma 10 puntos; la partida se gana con
100 puntos y se pierde al quedarse sin las 3 vidas iniciales.

Conceptos aplicados:

- diferencia entre `struct` (miembros públicos por defecto) y `class` (privados por defecto),
- **encapsulamiento**: los atributos de `Nave` son privados y solo se modifican con métodos
  que validan la operación (`moverIzquierda()`, `reducirVida()`, `incrementarScore()`),
- **constructor** que inicializa el objeto con valores válidos,
- **funcionalidad agregada:** puntuación acumulativa integrada en la clase, en el bucle
  principal y en el HUD.

## Controles

| Tecla + Enter | Acción |
|---------------|--------|
| `a` | mover a la izquierda |
| `d` | mover a la derecha |
| `f` | disparar |
| `x` (o solo Enter) | esperar un turno |
| `q` | salir |

## Cómo compilar y ejecutar

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -o juego src/main.cpp
./juego            # en Windows: juego.exe
./juego 42         # opcional: semilla fija para repetir la misma partida
```

Si el equipo no permite compilar, se puede pegar el contenido de `src/main.cpp` en
[OnlineGDB](https://www.onlinegdb.com/) (lenguaje C++).

## Estructura del repositorio

```
EEST1_LPR2026_ACT08_G03/
├── .gitignore
├── LICENSE
├── README.md
├── docs/
│   └── InformeEEST1_LPR2026_ACT08_G03_v1_0_0.pdf
└── src/
    └── main.cpp
```

## Repositorios

- GitHub: https://github.com/matuteXEN6/EEST1_LPR2026_ACT08_G03
- GitLab: https://gitlab.com/matuteXEN6/EEST1_LPR2026_ACT08_G03

## Licencia

MIT. Ver el archivo `LICENSE`.
