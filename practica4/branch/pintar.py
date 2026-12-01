import matplotlib.pyplot as plt
import csv

def dibujar_puntos(nombre_archivo):
    puntos_x = []
    puntos_y = []
    with open(nombre_archivo, 'r') as archivo:
        puntos = csv.reader(archivo)
        for punto in puntos:
            x, y = float(punto[0]), float(punto[1])
            puntos_x.append(x)
            puntos_y.append(y)
    puntos_x.append(puntos_x[0])
    puntos_y.append(puntos_y[0])
    
    plt.scatter(puntos_x, puntos_y, color='blue')
    plt.plot(puntos_x, puntos_y, color='red', linestyle='-')
    plt.xlabel('Coordenada X')
    plt.ylabel('Coordenada Y')
    plt.title('Problema del Viajante de Comercio')
    plt.show()

if __name__ == "__main__":
    dibujar_puntos('puntos.csv')
