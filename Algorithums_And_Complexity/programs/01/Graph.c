#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Vertice {
	unsigned int id; // Each Vertice will have a name that starts with a letter
};

struct Edge {
	struct Vertice V[2];
};

struct Graph {
	unsigned int n; // Amount of Vertices n of the Graph G ( n = |V(G)| )
	unsigned int m; // Amount of Edges m of the Graph G ( m = |E(G)| )
	struct Vertice* V;
	struct Edge* E;
	
};

void InitializeVertice(struct Vertice* V, unsigned int a){
	V->id = a;	
}
void InitializeEdge(struct Edge* E, unsigned int a,unsigned int b){
	InitializeVertice(&E->V[0],a);
	InitializeVertice(&E->V[1],b);
}


bool InitializeGraph(struct Graph* g,int n, int m, struct Vertice V[], struct Edge E[]){
	int i;
	g->n = n;
	g->m = m;

	g->V = (struct Vertice*)malloc(sizeof(struct Vertice)*n);
	if(g->V == NULL){
		return false;
	}


	g->E = (struct Edge*)malloc(sizeof(struct Edge)*m);
	if(g->E == NULL){
		return false;
	}
	for(i = 0; i < n; i++){
		g->V[i] = V[i];
	}
	for(i = 0; i < m; i++){
		g->E[i] = E[i];
	}


	return true;
}
void DestroyGraph(struct Graph* g){
	free(g->V);
	free(g->E);
}

void PrintVertice(struct Vertice v){
	printf("Vertice with name: %u\n", v.id);	
}

void PrintEdge(struct Edge e){
	printf("Edge connects %u with %u\n",e.V[0],e.V[1]);
}

void PrintGraph(struct Graph g){
	int i;
	printf("Graph of %u vertices and %u edges\n", g.n, g.m);
	for(i = 0; i < g.n; i++){
		PrintVertice(g.V[i]);
	}
	for(i = 0; i < g.m; i++){
		PrintEdge(g.E[i]);
	}
	
}



int main (void){
	struct Graph g;
	struct Vertice v[5];
	struct Edge e[4];

	


	InitializeVertice(&v[0], 0);
	InitializeVertice(&v[1], 1);
	InitializeVertice(&v[2], 2);
	InitializeVertice(&v[3], 3);
	InitializeVertice(&v[4], 4);
	InitializeEdge(&e[0], 0, 1);
	InitializeEdge(&e[1], 1, 2);
	InitializeEdge(&e[2], 3, 4);
	InitializeEdge(&e[3], 0, 4);
	InitializeGraph(&g, 5, 4, v, e);
	PrintGraph(g);
	DestroyGraph(&g);

	return 0;
}
