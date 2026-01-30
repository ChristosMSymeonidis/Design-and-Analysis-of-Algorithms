#include <iostream>
#include <vector>
#include <cstdlib> 
#include <ctime> 
#include <random> 
#include <algorithm> 
#include <cstring>

using namespace std;

struct PathInfo {
    int length;
    string moves;
    int startX;
    int startY;
    int dim;
};


PathInfo fun(int a[100][100], int x, int y, int n) {
    PathInfo pathInfo;
    pathInfo.length = 1; 
    pathInfo.startX = x;
    pathInfo.startY = y;
    pathInfo.dim = n;

    // Check all four possible moves from the current cell
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    char dir[] = {'U', 'R', 'D', 'L'};

    for (int move = 0; move < 4; move++) {
        int nx = x + dx[move], ny = y + dy[move];

        // Check if the move is valid and if the adjacent cell value is 1 greater than the current cell
        if (nx >= 0 && nx < n && ny >= 0 && ny < n && a[nx][ny] == a[x][y] + 1) {
            PathInfo newPathInfo = fun(a, nx, ny, n);

            // If the new path is longer, update the current path
            if (newPathInfo.length + 1 > pathInfo.length) {
                pathInfo.length = newPathInfo.length + 1;
                pathInfo.moves = dir[move] + newPathInfo.moves;
            }
        }
    }
    return pathInfo;
}



PathInfo helperfun(int a[100][100], int n) {
    PathInfo longestPathInfo;
    longestPathInfo.length = 0;
    

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            PathInfo pathInfo = fun(a, i, j, n);
            if (pathInfo.length > longestPathInfo.length) {
                longestPathInfo = pathInfo;
            }
        }
    }

    return longestPathInfo;
}

void initializeArray(int a[100][100], int dims) {
    vector<int> numbers;
    for (int i = 1; i <= dims*dims; i++) { // changed dims*dims + 1 to dims*dims
        numbers.push_back(i);
    }

    // Create a random number generator
    default_random_engine generator(time(0));

    // Shuffle the numbers
    shuffle(numbers.begin(), numbers.end(), generator);

    // Fill the array with the shuffled numbers
    for (int i = 0; i < dims; i++) {
        for (int j = 0; j < dims; j++) {
            a[i][j] = numbers[i*dims + j];
        }
    }
}

void printArray(int a[100][100], int dims) {
    for (int i = 0; i < dims; i++) {
        for (int j = 0; j < dims; j++) {
            printf("%4d ", a[i][j]); // print each number with a width of 4
        }
        cout << endl;
    }
}

int main() {
    int seed = time(0); // get the current time
    cout << "Seed: " << seed << endl;   
    srand(seed); // set the random seed to the current time
    int dims[4];
    dims[0] = 3;
    dims[1] = 4;
    dims[2] = 5;
    dims[3] = 6;

    for(int j = 0; j < 4; j++){
        int n = dims[j];
        int a[100][100];
        memset(a, -1, 100 * 100 * sizeof(int));
        initializeArray(a, n);

        cout << "Loop " << j+1 << " Array is:" << endl;
        printArray(a, n);

        PathInfo pathInfo = helperfun(a, n);

        cout << "The longest path found with length: " << pathInfo.length << endl;
        cout << "Path starts from " << a[pathInfo.startX][pathInfo.startY] << " and it is: ";
        int x = pathInfo.startX;
        int y = pathInfo.startY;
        
        int moves = pathInfo.moves.length();

        cout << a[x][y] << "-";

        for(int i = 0; i < moves; i++){
            if(pathInfo.moves[i] == 'U'){
                x--;
            }
            else if(pathInfo.moves[i] == 'D'){
                x++;
            }
            else if(pathInfo.moves[i] == 'L'){
                y--;
            }
            else if(pathInfo.moves[i] == 'R'){
                y++;
            }
            
            if (i == moves - 1){
                cout << a[x][y];
            }
            else{
                cout << a[x][y] << "-";
            }
        }
        
        cout << endl << endl;
    }

    return 0;
}
