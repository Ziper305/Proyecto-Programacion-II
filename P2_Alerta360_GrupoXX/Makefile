CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic
LIB = Incidencia.cpp ListaIncidencias.cpp ColaIngreso.cpp IndiceBST.cpp \
      HeapPrioridad.cpp PilaDeshacer.cpp GrafoCampus.cpp SistemaAlerta.cpp

alerta360: *.cpp *.h
	$(CXX) $(CXXFLAGS) *.cpp -o alerta360

# Pruebas unitarias con sanitizadores de memoria (Linux/macOS)
test:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -I. pruebas/test_estructuras.cpp $(LIB) -o test_estructuras
	./test_estructuras

pruebas: alerta360
	bash pruebas/ejecutar_pruebas.sh

clean:
	rm -f alerta360 alerta360.exe test_estructuras alerta360_asan
