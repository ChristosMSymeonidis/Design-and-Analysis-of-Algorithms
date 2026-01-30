#include <iostream>
#include <vector>
#include <algorithm>
#include <locale>
#include <chrono>
#include <climits>


using namespace std::chrono;

using namespace std;

// Node data structure
struct node {
    int vertex;  // Node
    int weight;
    struct node* next;  // Next node
};

// Graph  data structure
struct Graph{
    int numVertices; // Number of vertices
    struct node** adjLists;  // Adjacency lists
    int* visited; // Array to keep track of visited nodes
};

// A utility function to create a new adjacency list node
struct node* createNode(int v,int weight) {
    struct node* newNode = new node;
    newNode->vertex = v;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

// A utility function that creates a graph of V vertices
struct Graph* createGraph(int vertices) {
    int i;
    struct Graph* graph = new Graph;
    graph->numVertices = vertices;
    graph->adjLists = new node*[vertices];
    graph->visited = new int[vertices];
    for (i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->visited[i] = -1;
    }
    return graph;
}



// Adds an edge to an undirected graph
void addEdge(struct Graph* graph, int src, int dest,int weight) {
    // Insert an edge from src to dest
    struct node* newNode = createNode(dest,weight);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
    // Insert an edge from dest to src
    newNode = createNode(src,weight);
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}


// Function to help with Prim's algorithm
int minCost(int cost[], int visited[], int V) {
	int min = INT_MAX, min_index;
	for (int v = 0; v < V; v++)
		if (visited[v] == -1 && cost[v] < min)
			min = cost[v], min_index = v;
	return min_index;
}

// Function to implement Prim's algorithm
void prim(Graph* graph, int start_vertex) {
    
    int V = graph->numVertices;
	int cost[V]; // Cost array
	int parent[V]; // Parent array
	int i,j;
	for (i = 0; i < V; i++) { // Initialize cost and parent arrays
		cost[i] = INT_MAX;
		parent[i] = -1;
	}
	cost[start_vertex] = 0; // Cost of start vertex is 0
    // Find the minimum cost edge for each vertex
	for (i = 1; i < V; i++) {
		int u = minCost(cost, graph->visited, V);
		graph->visited[u] = u;
		struct node* adjlistnode = graph->adjLists[u];
		while (adjlistnode != NULL) {
			int v = adjlistnode->vertex; // Get the vertex
            // If the vertex has not been visited and the weight is less than the cost
			if (graph->visited[v] == -1 && adjlistnode->weight < cost[v]) { 
				cost[v] = adjlistnode->weight;
				parent[v] = u;
			}
			adjlistnode = adjlistnode->next;
		}
	}
	cout << "Edge \t Weight" << endl;
	for (int i = 1; i < V; i++)
		cout << parent[i] << " - " << i << " \t " << cost[i] << endl;
}



int main() {
    // Create a graph
    int V = 6;
    struct Graph* graph = createGraph(V);
    
    addEdge(graph, 0, 1, 4);
    addEdge(graph, 0, 2, 3);
    addEdge(graph, 0, 3, 4);
    addEdge(graph, 0, 5, 6);
    addEdge(graph, 1, 2, 3);
    addEdge(graph, 1, 4, 4);
    addEdge(graph, 1, 5, 6);
    addEdge(graph, 2, 4, 3);
    addEdge(graph, 2, 5, 3);
    addEdge(graph, 3, 4, 6);
    addEdge(graph, 3, 5, 4);
    addEdge(graph, 4, 5, 4);

    auto start = high_resolution_clock::now();
    prim(graph, 0);
    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);
    cout << "Elapsed time in microseconds: " << duration.count() << " us" << endl;
    
    system("PAUSE"); 
    return 0;
}