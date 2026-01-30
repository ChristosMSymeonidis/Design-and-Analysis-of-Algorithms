#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <climits>
#include <stack>
#include <stdlib.h>     
#include <time.h>  
#include <queue>

using namespace std::chrono;


using namespace std;


#define TIME_FUNCTION(function_call) \
    do { \
        auto start = chrono::high_resolution_clock::now(); \
        function_call; \
        auto end = chrono::high_resolution_clock::now(); \
        auto duration = duration_cast<std::chrono::duration<double>>(end - start); \
        std::cout << "Time taken: " << duration.count() << " milliseconds" << std::endl; \
    } while(0)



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
	struct node* newNode = (node*)malloc(sizeof(struct node));
    newNode->vertex = v;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

// A utility function that creates a graph of V vertices
struct Graph* createGraph(int vertices) {
    int i;
    struct Graph* graph = (Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = vertices;
    graph->adjLists = (node**)malloc(vertices * sizeof(struct node*));
    graph->visited = (int*)malloc(vertices * sizeof(int));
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

// Helper function to find the set of an element i (uses path compression)
int find(int i, int parent[]) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent[i], parent);  // Path compression
}

// Helper function to do union of two subsets u and v (uses union by rank)
void mergeSet(int u, int v, int parent[], int rank[]) {
    int uRoot = find(u, parent);
    int vRoot = find(v, parent);

    if (uRoot != vRoot) { // If u and v are not in the same set
        if (rank[uRoot] < rank[vRoot]) { 
            parent[uRoot] = vRoot; // Make vRoot parent of uRoot
        } else if (rank[uRoot] > rank[vRoot]) { 
            parent[vRoot] = uRoot; // Make uRoot parent of vRoot
        } else { // If ranks are the same, make one as root and increment its rank by one
            parent[vRoot] = uRoot;
            rank[uRoot]++;
        }
    }
}

// Function to help with Reverse Delete algorithm
void removeEdge(struct Graph* graph, int src, int dest) {
    // Remove the edge from src to dest
    struct node* temp = graph->adjLists[src];
    struct node* prev = NULL;
    // Find the edge in the adjacency list
    while (temp != NULL && temp->vertex != dest) {
        prev = temp;
        temp = temp->next;
    }
    // Remove the edge
    if (temp != NULL) {
        if (prev != NULL) {
            prev->next = temp->next;
        } else {
            graph->adjLists[src] = temp->next;
        }
        free(temp);
    }
    // Remove the edge from dest to src
    temp = graph->adjLists[dest];
    prev = NULL;
    // Find the edge in the adjacency list
    while (temp != NULL && temp->vertex != src) {
        prev = temp;
        temp = temp->next;
    }
    // Remove the edge
    if (temp != NULL) {
        if (prev != NULL) {
            prev->next = temp->next;
        } else {
            graph->adjLists[dest] = temp->next;
        }
        free(temp);
    }
}

// Function to perform BFS on a graph from a starting vertex
void bfs(struct Graph* graph, int start, int V) {
    int* queue = new int[V];
    int front = 0;
    int rear = 0;

    graph->visited[start] = 1;
    queue[rear] = start;
    rear++;

    while (front != rear) {
        int currentVertex = queue[front];
        front++;

        struct node* temp = graph->adjLists[currentVertex];
        while (temp) {
            int adjVertex = temp->vertex;

            if (graph->visited[adjVertex] == 0) {
                queue[rear] = adjVertex;
                rear++;
                graph->visited[adjVertex] = 1;
            }
            temp = temp->next;
        }
    }
}

// Function to check if a graph is connected using BFS
bool isConnected(struct Graph* graph, int V) {
    for (int i = 0; i < graph->numVertices; i++) {
        graph->visited[i] = 0;
    }

    bfs(graph, 0, V);

    for (int i = 0; i < graph->numVertices; i++) {
        if (graph->visited[i] == 0) {
            return false;
        }
    }

    return true;
}

// Implementation of Kruskal's algorithm
void kruskalMST(Graph* graph) {
    vector<vector<int>> edgelist;
    int V = graph->numVertices;
    int parent[V];
    int rank[V];

    // Initialize parent and rank arrays
    for (int i = 0; i < V; i++) {
        parent[i] = -1;
        rank[i] = 0;
    }

    // Populate the edge list
    for (int i = 0; i < V; i++) {
        struct node* adjlistnode = graph->adjLists[i];
        while (adjlistnode != NULL) {
            if (i < adjlistnode->vertex) {
                edgelist.push_back({adjlistnode->weight, i, adjlistnode->vertex});
            }
            adjlistnode = adjlistnode->next;
        }
    }

    // Sort the edge list based on the weight of the edges
    sort(edgelist.begin(), edgelist.end());

    int e = 0;
    int i = 0;

    while (e < V - 1 && i < edgelist.size()) {
        int weight = edgelist[i][0];
        int u = edgelist[i][1];
        int v = edgelist[i][2];

        int uRoot = find(u, parent);
        int vRoot = find(v, parent);

        if (uRoot != vRoot) {
            mergeSet(uRoot, vRoot, parent, rank);
            e++;
        }
        i++;
    }
}

// Function to perform Reverse Delete algorithm
void reversedeleteMST(struct Graph* graph) {

	vector<vector<int> > edgelist;
	int V=graph->numVertices;
	for (int i = 0; i < V; i++) {
		struct node* adjlistnode = graph->adjLists[i];
		while (adjlistnode != NULL) {
			vector<int> edge;
			edge.push_back(adjlistnode->weight);
			edge.push_back(adjlistnode->vertex);
			edge.push_back(i);
			edgelist.push_back(edge);
			adjlistnode = adjlistnode->next;
		}
	}

	sort(edgelist.begin(), edgelist.end());
	for (int i = 0; i < edgelist.size(); i++)
		if(edgelist[i][1]>edgelist[i][2])
			swap(edgelist[i][1],edgelist[i][2]);

	for (int i = 0; i < edgelist.size(); i++){
		for (int j = i+1; j < edgelist.size(); j++){
			if (edgelist[i][1] == edgelist[j][1]&&edgelist[i][2] == edgelist[j][2]){
				edgelist.erase(edgelist.begin()+j);
				j--;
			}
		}
	}	
	for (int i=edgelist.size()-1; i>=0; i--){
        struct Graph* temp_graph = createGraph(V);
        for (int j = 0; j < edgelist.size(); j++) 
            if (i!=j)
                addEdge(temp_graph,edgelist[j][1],edgelist[j][2],edgelist[j][0]);

        if(isConnected(temp_graph,V))
            edgelist.erase(edgelist.begin()+i);
	}
}


// Implementation of Prim's algorithm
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
			int v = adjlistnode->vertex;
			if (graph->visited[v] == -1 && adjlistnode->weight < cost[v]) {
				cost[v] = adjlistnode->weight;
				parent[v] = u;
			}
			adjlistnode = adjlistnode->next;
		}
	}
}

// Fucnction that creates a random graph with V vertices and E edges
struct Graph* createRandomGraph(int vertices, int maxEdges, int maxWeight) {
    // Initialize random number generator
    srand(time(NULL));

    // Create a new graph
    struct Graph* graph = createGraph(vertices);

    // For each vertex
    for (int src = 0; src < vertices; src++) {
        // Generate a random number of edges
        int numEdges = rand() % (maxEdges + 1);

        // For each edge
        for (int i = 0; i < numEdges; i++) {
            // Select a random destination vertex
            int dest = rand() % vertices;

            // Check if an edge from src to dest already exists
            struct node* temp = graph->adjLists[src];
            while (temp != NULL) {
                if (temp->vertex == dest) {
                    break;  // Edge already exists, so break the loop
                }
                temp = temp->next;
            }

            // If edge already exists, continue to next iteration
            if (temp != NULL) {
                continue;
            }

            // Select a random weight
            int weight = rand() % (maxWeight + 1);

            // Add the edge to the graph
            addEdge(graph, src, dest, weight);
        }
    }

    return graph;
}


int main() {

    for(int i = 0; i < 10; i++){
        // Create a graph
        int V =  rand() % 800 + 1;
        int maxE = rand() % 100 + 1;
        int maxW = rand() % 100 + 1;
        struct Graph* graph = createGraph(V);
        
        // Add edges to the graph
        graph = createRandomGraph(V, maxE, maxW);

        cout << "==========================================================" << endl;
        cout << "Loop " << i+1 << endl;  
        cout << "Graph with " << V << " vertices and " << maxE << " max edges per vertex" << endl;

        // Prim's algorithm
        cout << "Prim's algorithm:" << endl;
        TIME_FUNCTION(prim(graph, 0));


        // Kruskal's algorithm
        cout << "Kruskal's algorithm:" << endl;
        TIME_FUNCTION(kruskalMST(graph));

        // Reverse Delete algorithm
        cout << "Reverse Delete algorithm:" << endl;
        TIME_FUNCTION(reversedeleteMST(graph));

        
    }

    return 0;
}
