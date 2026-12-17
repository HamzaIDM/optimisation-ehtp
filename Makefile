# Compile les TP en C : `make` puis lancer par exemple ./bin/newton
CC ?= gcc
CFLAGS ?= -O2 -Wall -Wno-unused-result
B = bin
SC = 03-sans-contraintes
AC = 04-avec-contraintes

all: $(B)/gradient $(B)/gradient_pas_fixe $(B)/gradient_pas_optimal $(B)/gradient_conjugue \
     $(B)/newton $(B)/dfp $(B)/penalisation_2d $(B)/penalisation_3d $(B)/dijkstra

$(B):
	mkdir -p $(B)

$(B)/gradient: $(SC)/TP1/exo1/main.c $(SC)/TP1/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP1/lib $^ -o $@ -lm
$(B)/gradient_pas_fixe: $(SC)/TP1/exo2/main.c $(SC)/TP1/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP1/lib $^ -o $@ -lm
$(B)/gradient_pas_optimal: $(SC)/TP1/exo3/main.c $(SC)/TP1/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP1/lib $^ -o $@ -lm
$(B)/gradient_conjugue: $(SC)/TP2/exo1/main.c $(SC)/TP2/lib/outils.c $(SC)/TP2/lib/gradientConjugue.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP2/lib $^ -o $@ -lm
$(B)/newton: $(SC)/TP3/exo1/main.c $(SC)/TP3/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP3/lib $^ -o $@ -lm
$(B)/dfp: $(SC)/TP3/exo2/main.c $(SC)/TP3/exo2/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(SC)/TP3/exo2/lib $^ -o $@ -lm
$(B)/penalisation_2d: $(AC)/TP4/exo1/main.c $(AC)/TP4/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(AC)/TP4/lib $^ -o $@ -lm
$(B)/penalisation_3d: $(AC)/TP5/exo1/main.c $(AC)/TP5/lib/outils.c | $(B)
	$(CC) $(CFLAGS) -I$(AC)/TP5/lib $^ -o $@ -lm
$(B)/dijkstra: 02-graphes/dijkstra.cpp | $(B)
	$(CXX) -O2 $< -o $@

clean:
	rm -rf $(B)

.PHONY: all clean
