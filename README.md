<h1 align="center">⚙️ Algorítmica · UGR</h1>

<p align="center">
  Prácticas de Algorítmica del Doble Grado en Informática y Matemáticas (Universidad de Granada).<br>
  Análisis de la eficiencia de algoritmos y técnicas de diseño (<b>divide y vencerás, voraces, backtracking y branch & bound</b>) en <b>C++</b>.
</p>

---

## 👥 Proyecto en equipo

Las prácticas se han hecho entre **3 personas**, repartiéndonos los algoritmos. En la práctica 1, **yo me encargué de inserción y burbuja**.

---

## 🗂️ Prácticas

| | Práctica | Contenido |
|:-:|---|---|
| ⏱️ | [**P1** · Eficiencia empírica](./practica1) | Ordenación (burbuja, inserción, selección, mergesort, quicksort, heapsort), Fibonacci, Hanoi y Floyd. Mediciones de tiempo y ajuste de curvas |
| 🧩 | [**P2** · Divide y vencerás](./practica2) | Suma máxima de un subvector, enlosar y primeras heurísticas del viajante de comercio |
| 🍬 | [**P3** · Algoritmos voraces](./practica3) | Hijo predilecto, exámenes en aulas, ciudades y el viajante de comercio en varias versiones |
| 🌳 | [**P4** · Backtracking y Branch & Bound](./practica4) | Viajante de comercio exacto con backtracking, con cotas, y con branch & bound |

---

## ⏱️ P1 · Eficiencia empírica

Cada algoritmo se ejecuta con tamaños crecientes, se mide el tiempo y se ajusta la curva teórica: los tres de orden cuadrático (burbuja, inserción y selección) siguen una parábola.

<table align="center">
  <tr>
    <td align="center"><img src="practica1/imagenes/burbuja%20solo.png" width="300"><br><b>Burbuja</b></td>
    <td align="center"><img src="practica1/imagenes/insercion%20solo.png" width="300"><br><b>Inserción</b></td>
    <td align="center"><img src="practica1/imagenes/seleccion%20solo.png" width="300"><br><b>Selección</b></td>
  </tr>
</table>

---

## 🧩 P2 · El viajante con vecino más cercano

Recorrido obtenido con la heurística del vecino más cercano sobre el dataset `ulysses16`.

<p align="center">
  <img src="practica2/captura_ejemplo_vecino1.png" alt="Recorrido por vecino más cercano" width="55%">
</p>

---

## 🍬 P3 · Eficiencia de las versiones del viajante

Tiempo de ejecución de una de las versiones voraces del viajante frente al tamaño del problema.

<p align="center">
  <img src="practica3/ej4/grf2.png" alt="Tiempo de ejecución del viajante (versión 2)" width="55%">
</p>

---

## 🌳 P4 · Viajante exacto

Recorrido óptimo encontrado con backtracking y con branch & bound.

<table align="center">
  <tr>
    <td align="center"><img src="practica4/TSP_backtracking.png" width="380"><br><b>Backtracking</b></td>
    <td align="center"><img src="practica4/branch/prueba.png" width="380"><br><b>Branch & Bound</b></td>
  </tr>
</table>

Comparativa de la fuerza bruta frente al backtracking:

<p align="center">
  <img src="practica4/fuerza_bruta_vs_back4.png" alt="Fuerza bruta frente a backtracking" width="90%">
</p>

---

## 🚀 Cómo compilarlo y ejecutarlo

Cada programa es un fichero C++ independiente:

```bash
g++ -O2 practica4/backtracking/BackTracking.cpp -o backtracking
./backtracking
```

Los scripts `.sh` de cada práctica lanzan las mediciones y generan los `.dat`, que se dibujan con **gnuplot**. Los recorridos del viajante se dibujan con los `pintar.py` de la práctica 4.

---
