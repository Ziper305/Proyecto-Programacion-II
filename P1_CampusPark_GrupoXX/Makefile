CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic

campuspark: main.cpp estacionamiento.cpp estacionamiento.h
	$(CXX) $(CXXFLAGS) main.cpp estacionamiento.cpp -o campuspark

pruebas: campuspark
	bash pruebas/ejecutar_pruebas.sh

clean:
	rm -f campuspark campuspark.exe
