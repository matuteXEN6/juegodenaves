# juegodenaves

**Simulador de combate espacial en consola — Actividad 8**
Programación Orientada a Objetos (POO) en C++ — `class Nave`

| Campo | Valor |
|---|---|
| Estudiante | Mateo Roberts |
| Institución | E.E.S.T. N.° 1 "Eduardo Ader", Vicente López |
| Curso | Laboratorio de Programación (LPR) — 5.° año 3.° A-B |
| Docentes | Prof. York Elías Mansilla Muñoz y Prof. Yamil Ganduglia |
| Versión | 1.0.0 |
| Repositorios | [GitHub](https://github.com/matuteXEN6/juegodenaves.git) · [GitLab](https://gitlab.com/maturoberts7/juegodenaves.git) |

## Descripción

`juegodenaves` es un juego por turnos en consola escrito en C++11. El jugador
ingresa su nombre y apellido, controla una nave (`A`), dispara proyectiles (`|`)
y destruye asteroides (`*`). Cada asteroide vale **10 puntos** y la partida se
gana al alcanzar **100 puntos**. La nave comienza con **3 vidas** y puede
activar un **escudo** de 3 cargas que absorbe impactos. La dificultad crece con
el puntaje: cuanto más alto es el marcador, más asteroides aparecen.

El objetivo de la actividad es pasar de las `struct` a una `class` con
atributos privados, constructor y métodos públicos que validen cada cambio de
estado.

## Controles

| Tecla + Enter | Acción |
|---|---|
| `a` | Mover la nave a la izquierda |
| `d` | Mover la nave a la derecha |
| `f` | Disparar un proyectil |
| `e` | Activar el escudo (3 cargas) |
| `x` o Enter | Esperar un turno |
| `q` | Salir de la partida |

Los comandos no distinguen mayúsculas de minúsculas. Un comando inválido
muestra un aviso y no consume el turno.

## Compilación y ejecución

Requiere un compilador de C++11 o superior (g++ recomendado). No usa
bibliotecas externas.

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -o juego.exe src/main.cpp
./juego.exe
```

En Linux o macOS:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -o juego src/main.cpp
./juego
```

Semilla opcional para repetir una partida:

```bash
./juego.exe 18
```

Si no hay compilador disponible, el contenido de `src/main.cpp` puede pegarse
en [OnlineGDB](https://www.onlinegdb.com/) (lenguaje C++).

## Estructura del repositorio

```text
juegodenaves/
├── .gitattributes
├── .gitignore
├── LICENSE
├── README.md
├── CHANGELOG.md
├── src/
│   └── main.cpp
├── capturas/
│   ├── combate_consola.png
│   └── diagrama_clases.png
└── docs/
    ├── InformeEEST1_LPR2026_ACT08_RobertsMateo_v1.0.0.pdf
    └── manuales/
        ├── manual_programador_v1.0.0.pdf
        └── manual_usuario_v1.0.0.pdf
```

## Documentación

- **Informe APA 7:** `docs/InformeEEST1_LPR2026_ACT08_RobertsMateo_v1.0.0.pdf`
- **Manual del programador:** `docs/manuales/manual_programador_v1.0.0.pdf`
- **Manual del usuario:** `docs/manuales/manual_usuario_v1.0.0.pdf`
- **Captura de ejecución:** `capturas/combate_consola.png`
- **Diagrama de clases:** `capturas/diagrama_clases.png`

## Características implementadas

- Clase `Nave` con atributos privados (`nombre`, `x`, `y`, `vidas`, `score`,
  `escudo`) y métodos públicos de acceso controlado.
- Constructor con lista de inicialización y validación de rangos.
- Encapsulamiento comprobado: `jugador.vidas = -999;` no compila.
- **Puntuación acumulativa** (funcionalidad extra del anexo): `score` e
  `incrementarScore()`; victoria a los 100 puntos.
- Escudo de 3 cargas con `activarEscudo()` y consumo controlado en
  `recibirImpacto()`.
- Dificultad progresiva según el puntaje.
- Nombre del piloto visible en el HUD y en la captura de ejecución.

## Verificación

Compilado con MinGW-w64 GCC 16.2.0 y verificado sin errores ni advertencias:

```text
g++ -std=c++11 -Wall -Wextra -pedantic -o juego.exe src/main.cpp
```

Pruebas funcionales realizadas: compilación, salida con `q`, comando inválido,
disparo, escudo, derrota, victoria y acceso a atributo privado. Todas
finalizaron correctamente.

## Licencia

Distribuido bajo licencia MIT. Ver [LICENSE](LICENSE).
