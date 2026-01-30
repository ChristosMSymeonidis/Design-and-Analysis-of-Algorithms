#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>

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

// Helper function to find the root of i.
int find(int i, int parent[]) {
    if (parent[i] == -1)
        return i;
    return parent[i] = find(parent[i], parent);
}

// Helper function to do union of two subsets u and v (uses union by rank)
void mergeSet(int u, int v, int parent[], int rank[]) {
    int uRoot = find(u, parent);
    int vRoot = find(v, parent);

    if (uRoot != vRoot) {
        if (rank[uRoot] < rank[vRoot]) {
            parent[uRoot] = vRoot;
        } else if (rank[uRoot] > rank[vRoot]) {
            parent[vRoot] = uRoot;
        } else {
            parent[vRoot] = uRoot;
            rank[uRoot]++;
        }
    }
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
    cout << "Edge \t Weight" << endl;

    while (e < V - 1 && i < edgelist.size()) {
        int weight = edgelist[i][0];
        int u = edgelist[i][1]; // Source vertex
        int v = edgelist[i][2]; // Destination vertex
        // Find the root of the vertices
        int uRoot = find(u, parent);
        int vRoot = find(v, parent);
        if (uRoot != vRoot) { // If the vertices are not in the same set
            mergeSet(uRoot, vRoot, parent, rank); // Union the sets
            cout << u << " - " << v << "\t   " << weight << endl;
            e++;
        }
        i++;
    }
}




int main() {
    // Create a graph
    int V = 6;
    Graph* graph = createGraph(V);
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
    kruskalMST(graph);
    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);
    cout << "Elapsed time in microseconds: " << duration.count() << "us" << endl;
    return 0;
}
