#include <iostream>
#include <string>
#include "node_lista.h"
#include "node_adyacente.h"
#include "grafo_lista.h"
#include "grafo_lista.cpp"
#include "grafo_matriz.h"
#include "grafo_matriz.cpp"
#include "recorridos.h"
#include "recorridos.cpp"

using namespace std;

struct Ciudad {
    int id;
    string nombre;

    bool operator==(const Ciudad& otra) const {
        return id == otra.id;
    }
    bool operator!=(const Ciudad& otra) const {
        return id != otra.id;
    }
};

ostream& operator<<(ostream& os, const Ciudad& c) {
    os << c.nombre << "(" << c.id << ")";
    return os;
}

int main() {
    try {
        cout << "===============================" << endl;
        cout << "   PRUEBA COMPLETA: MATRIZ" << endl;
        cout << "===============================" << endl;
        grafoMatriz<int> gm(true, 4);
        gm.insertarVertice(1);
        gm.insertarVertice(2);
        gm.insertarVertice(3);
        gm.insertarVertice(4);
        gm.insertarVertice(5); // Prueba redimensionamiento dinamico

        gm.insertarArista(1, 2, 4);
        gm.insertarArista(1, 3, 2);
        gm.insertarArista(3, 2, 1);
        gm.insertarArista(2, 4, 5);
        gm.insertarArista(3, 4, 8);
        gm.insertarArista(4, 5, 3);

        gm.mostrarGrafo();
        matrizBFS(gm, 1);
        matrizDFS(gm, 1);
        caminoMasCorto_matriz(gm, 1, 5);

        gm.eliminarArista(3, 2);
        gm.eliminarVertice(4);
        cout << "\n[Matriz tras eliminar arista (3->2) y vertice 4]" << endl;
        gm.mostrarGrafo();
        caminoMasCorto_matriz(gm, 1, 5); // Debe indicar que no existe camino

        cout << "\n===============================" << endl;
        cout << "   PRUEBA COMPLETA: LISTA" << endl;
        cout << "===============================" << endl;
        grafoLista<string> gl(true);
        gl.insertarVertice("A");
        gl.insertarVertice("B");
        gl.insertarVertice("C");
        gl.insertarVertice("D");

        gl.insertarArista("A", "B", 2);
        gl.insertarArista("A", "C", 5);
        gl.insertarArista("B", "D", 4);
        gl.insertarArista("C", "D", 1);

        gl.mostrarGrafo();
        listaBFS(gl, string("A"));
        listaDFS(gl, string("A"));
        caminoCorto_lista(gl, string("A"), string("D"));

        gl.eliminarArista("B", "D");
        cout << "\n[Lista tras eliminar arista B->D]" << endl;
        gl.mostrarGrafo();
        caminoCorto_lista(gl, string("A"), string("D")); // Ahora toma A -> C -> D (peso 6)

        gl.eliminarVertice("C");
        cout << "\n[Lista tras eliminar vertice C]" << endl;
        gl.mostrarGrafo();
        caminoCorto_lista(gl, string("A"), string("D")); // No existe camino
	
		cout << "\n=== PRUEBA CON TIPO PERSONALIZADO (struct Ciudad) ===" << endl;
		Ciudad c1{1, "Maracaibo"};
		Ciudad c2{2, "Caracas"};
		Ciudad c3{3, "Valencia"};

		grafoLista<Ciudad> mapa(false); // No dirigido
		mapa.insertarVertice(c1);
		mapa.insertarVertice(c2);
		mapa.insertarVertice(c3);

		mapa.insertarArista(c1, c2, 700);
		mapa.insertarArista(c1, c3, 550);
		mapa.insertarArista(c3, c2, 160);

		mapa.mostrarGrafo();
		listaBFS(mapa, c1);
		caminoCorto_lista(mapa, c1, c2); // Debe elegir Maracaibo -> Valencia -> Caracas (710)

		cout << "\n=== PRUEBA CON CHAR ===" << endl;
		grafoMatriz<char> gChar(true, 3);
		gChar.insertarVertice('X');
		gChar.insertarVertice('Y');
		gChar.insertarVertice('Z');
		gChar.insertarArista('X', 'Y', 10);
		gChar.insertarArista('Y', 'Z', 5);
		matrizDFS(gChar, 'X');
		caminoMasCorto_matriz(gChar, 'X', 'Z');

		cout << "\n=== PRUEBA CON DOUBLE ===" << endl;
		grafoMatriz<double> gDouble(true, 3);
		gDouble.insertarVertice(1.5);
		gDouble.insertarVertice(2.5);
		gDouble.insertarVertice(3.5);
		gDouble.insertarArista(1.5, 2.5, 3);
		gDouble.insertarArista(2.5, 3.5, 4);
		gDouble.mostrarGrafo();
		matrizBFS(gDouble, 1.5);
		caminoMasCorto_matriz(gDouble, 1.5, 3.5);
		
		cout << "\n=== PRUEBA GRAFO DIRIGIDO (MATRIZ Y LISTA) ===" << endl;

		// 1. Matriz dirigida (dirigido = true)
		grafoMatriz<int> gmDir(true, 3);
		gmDir.insertarVertice(10);
		gmDir.insertarVertice(20);
		gmDir.insertarVertice(30);

		gmDir.insertarArista(10, 20, 5); // Solo 10 -> 20
		gmDir.insertarArista(20, 30, 7); // Solo 20 -> 30
		gmDir.mostrarGrafo();
		caminoMasCorto_matriz(gmDir, 10, 30); // Debe llegar: 10 -> 20 -> 30 (peso 12)
		caminoMasCorto_matriz(gmDir, 30, 10); // No debe existir camino en sentido inverso

		gmDir.eliminarArista(10, 20); // Solo borra 10 -> 20
		cout << "[Matriz dirigida tras eliminar arista 10->20]" << endl;
		gmDir.mostrarGrafo();
		caminoMasCorto_matriz(gmDir, 10, 30); // Ya no debe haber camino desde 10 a 30

		// 2. Lista dirigida (dirigido = true)
		grafoLista<string> glDir(true);
		glDir.insertarVertice("A");
		glDir.insertarVertice("B");
		glDir.insertarVertice("C");

		glDir.insertarArista("A", "B", 3); // Solo A -> B
		glDir.insertarArista("B", "C", 2); // Solo B -> C
		glDir.mostrarGrafo();
		caminoCorto_lista(glDir, string("A"), string("C")); // Debe llegar: A -> B -> C (peso 5)
		caminoCorto_lista(glDir, string("C"), string("A")); // No debe existir camino desde C a A

		glDir.eliminarArista("A", "B"); // Solo elimina la arista A -> B
		cout << "[Lista dirigida tras eliminar arista A->B]" << endl;
		glDir.mostrarGrafo();
		caminoCorto_lista(glDir, string("A"), string("C")); // Ya no debe existir camino
		
		cout << "\n=== PRUEBA GRAFO NO DIRIGIDO (MATRIZ Y LISTA) ===" << endl;

		// 1. Matriz no dirigida (dirigido = false)
		grafoMatriz<int> gmNoDir(false, 3);
		gmNoDir.insertarVertice(10);
		gmNoDir.insertarVertice(20);
		gmNoDir.insertarVertice(30);

		gmNoDir.insertarArista(10, 20, 5); // Llena [10][20] y [20][10] con 5
		gmNoDir.insertarArista(20, 30, 7); // Llena [20][30] y [30][20] con 7
		gmNoDir.mostrarGrafo();
		caminoMasCorto_matriz(gmNoDir, 30, 10); // Debe llegar de 30 a 10 (peso 12) aunque se inserto 10->20 y 20->30

		gmNoDir.eliminarArista(10, 20); // Borra ambos sentidos
		cout << "[Matriz no dirigida tras eliminar arista 10-20]" << endl;
		gmNoDir.mostrarGrafo();

		// 2. Lista no dirigida (dirigido = false)
		grafoLista<string> glNoDir(false);
		glNoDir.insertarVertice("A");
		glNoDir.insertarVertice("B");
		glNoDir.insertarVertice("C");

		glNoDir.insertarArista("A", "B", 3); // Agrega A->B y B->A
		glNoDir.insertarArista("B", "C", 2); // Agrega B->C y C->B
		glNoDir.mostrarGrafo();
		caminoCorto_lista(glNoDir, string("C"), string("A")); // Debe llegar de C a A (peso 5)

		glNoDir.eliminarArista("A", "B"); // Elimina tanto A->B como B->A
		cout << "[Lista no dirigida tras eliminar arista A-B]" << endl;
		glNoDir.mostrarGrafo();
	
	
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
	
	cout << "\nPresiona Enter para salir...";
	cin.get();
    return 0;
}