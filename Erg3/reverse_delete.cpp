#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <climits>
#include <stack>
#include <map>
#include <queue>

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

// Function to help with Kruskal's algorithm
int find(int i, int parent[]) {
	if (parent[i] == -1)
		return i;
	return find(parent[i], parent);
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
    // Sort the edges in non-decreasing order of their weights
	sort(edgelist.begin(), edgelist.end());
    // Reverse the order of the edges
	for (int i = 0; i < edgelist.size(); i++)
		if(edgelist[i][1]>edgelist[i][2])
			swap(edgelist[i][1],edgelist[i][2]);
    // Remove duplicate edges
	for (int i = 0; i < edgelist.size(); i++){
		for (int j = i+1; j < edgelist.size(); j++){
			if (edgelist[i][1] == edgelist[j][1]&&edgelist[i][2] == edgelist[j][2]){
				edgelist.erase(edgelist.begin()+j);
				j--;
			}
		}
	}
	cout << "Edge \t Weight" << endl;	
	for (int i=edgelist.size()-1; i>=0; i--){
        struct Graph* temp_graph = createGraph(V);
        for (int j = 0; j < edgelist.size(); j++) 
            if (i!=j)
                addEdge(temp_graph,edgelist[j][1],edgelist[j][2],edgelist[j][0]);

        if(isConnected(temp_graph,V))
            edgelist.erase(edgelist.begin()+i);

        else
            cout << edgelist[i][1] << " - " << edgelist[i][2] << "\t   "<< edgelist[i][0]<<" \n";
	}
}

int main() {
    // Create a graph
    int V = 12;
    struct Graph* graph = createGraph(V);
    addEdge(graph, 0, 1, 5);
    addEdge(graph, 0, 4, 3);
    addEdge(graph, 0, 5, 5);
    addEdge(graph, 1, 2, 6);
    addEdge(graph, 1, 3, 4);
    addEdge(graph, 2, 3, 4);
    addEdge(graph, 3, 5, 5);
    addEdge(graph, 3, 6, 2);
    addEdge(graph, 3, 7, 8);
    addEdge(graph, 4, 5, 3);
    addEdge(graph, 4, 8, 7);
    addEdge(graph, 5, 6, 3);
    addEdge(graph, 6, 7, 7);
    addEdge(graph, 6, 10, 8);
    addEdge(graph, 6, 8, 12);
    addEdge(graph, 8, 9, 4);
    addEdge(graph, 9, 11, 6);
    addEdge(graph, 9, 10, 5);

    auto start = high_resolution_clock::now();
    reversedeleteMST(graph);
    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);
    cout << "Elapsed time in microseconds: " << duration.count() << "us" << endl;
    return 0;
}
