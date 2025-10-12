#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Vertice {
	char x; // Each Vertice will have a name that starts with a letter....
	unsigned int y; // Or.... a number :o
};

struct Edge {
	struct Vertice V[2];
	bool IsItNon;
};

struct Graph {
	unsigned int n; // Amount of Vertices n of the Graph G ( n = |V(G)| )
	unsigned int m; // Amount of Edges m of the Graph G ( m = |E(G)| )
	struct Vertice* V;
	struct Edge* E;
};

bool InitializeGraph(struct Graph* g,int n, int m){
	g->n = n;
	g->m = m;
	return true;
}

void PrintGraph(struct Graph g){
	printf("Graph of %u vertices and %u edges\n", g.n, g.m);
}



int main (void){
	struct Graph g;
	InitializeGraph(&g, 5, 4);
	PrintGraph(g);
	return 0;
}
