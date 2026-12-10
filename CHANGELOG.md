# Changelog

Todos los cambios relevantes de este proyecto se documentan en este archivo.
El formato sigue las recomendaciones de [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/)
y el proyecto usa [Versionado Semántico](https://semver.org/lang/es/).

## [1.0.0] — 2026-12-09

### Agregado

- Clase `Nave` con atributos privados: `nombre`, `x`, `y`, `vidas`, `score` y
  `escudo`.
- Constructor `Nave(const string &, int, int, int)` con lista de inicialización
  y validación de posición y vidas.
- Métodos públicos `moverIzquierda()`, `moverDerecha()`, `activarEscudo()`,
  `recibirImpacto()`, `incrementarScore()` y getters de solo lectura.
- Funcionalidad extra de **puntuación acumulativa**: 10 puntos por asteroide y
  victoria a los 100 puntos.
- **Escudo** de 3 cargas que absorbe impactos antes de descontar vidas.
- **Dificultad progresiva**: la probabilidad de aparición de asteroides crece
  con el puntaje (35 % a 60 %).
- Solicitud del **nombre y apellido del piloto** al inicio, visible en el HUD y
  en el resumen final.
- Estructuras `Bala` y `Asteroide` para proyectiles y enemigos.
- Funciones auxiliares `dibujar()`, `disparar()`,
  `resolverBalasContraAsteroides()`, `generarAsteroide()` y
  `pedirNombrePiloto()`.
- Soporte de semilla opcional por línea de comandos para repetir partidas.
- Documentación completa: informe APA 7, manual del programador, manual del
  usuario, diagrama de clases y captura de ejecución.
- Archivos de repositorio: `.gitattributes`, `.gitignore`, `LICENSE` (MIT) y
  `README.md`.

### Verificado

- Compilación con `g++ -std=c++11 -Wall -Wextra -pedantic` sin errores ni
  advertencias (MinGW-w64 GCC 16.2.0).
- Pruebas funcionales de salida, comando inválido, disparo, escudo, derrota,
  victoria y encapsulamiento (atributo privado inaccesible desde `main()`).

### Publicado

- Repositorio GitHub: https://github.com/matuteXEN6/juegodenaves.git 
- Repositorio GitLab: https://gitlab.com/maturoberts7/juegodenaves.git

[1.0.0]: https://github.com/matuteXEN6/juegodenaves.git
