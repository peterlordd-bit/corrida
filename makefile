# Compilador
CXX = g++

# Flags comuns
CXXFLAGS = -Wall -O2


# Bibliotecas Allegro
ALLEGRO = -lallegro \
          -lallegro_primitives \
          -lallegro_image \
          -lallegro_font


# Bibliotecas GTKmm
GTK = $(shell pkg-config gtkmm-3.0 --cflags --libs)


# Programas gerados
TARGETS = corrida upload


all: $(TARGETS)


# Compilar jogo Allegro
corrida: main.cpp
	$(CXX) main.cpp -o corrida $(CXXFLAGS) $(ALLEGRO)


# Compilar upload GTK
upload: main2.cpp
	$(CXX) main2.cpp -o upload $(CXXFLAGS) $(GTK)


# Limpar arquivos gerados
clean:
	rm -f $(TARGETS)
