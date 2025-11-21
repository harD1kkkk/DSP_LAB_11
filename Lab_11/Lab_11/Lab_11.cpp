#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int MAX_N = 100;
const int INF = 1000000000;

int dist[MAX_N][MAX_N];
int nextVertex[MAX_N][MAX_N];
int n, m;

void initializeMatrices()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            dist[i][j] = INF;
            nextVertex[i][j] = -1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        dist[i][i] = 0;
        nextVertex[i][i] = i;
    }
}

void floydWarshall()
{
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (dist[i][k] < INF && dist[k][j] < INF)
                {
                    if (dist[i][j] > dist[i][k] + dist[k][j])
                    {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        nextVertex[i][j] = nextVertex[i][k];
                    }
                }
            }
        }
    }
}

void printMatrix()
{
    cout << "\nShortest distance matrix:\n\n";
    cout << setw(5) << " ";
    for (int j = 0; j < n; j++)
    {
        cout << setw(5) << (j + 1);
    }
    cout << "\n";

    for (int i = 0; i < n; i++)
    {
        cout << setw(5) << (i + 1);
        for (int j = 0; j < n; j++)
        {
            if (dist[i][j] == INF)
            {
                cout << setw(5) << "-";
            }
            else
            {
                cout << setw(5) << dist[i][j];
            }
        }
        cout << "\n";
    }
}

void printPath(int start, int end)
{
    if (nextVertex[start][end] == -1)
    {
        cout << "No path exists.\n";
        return;
    }

    cout << "Path: ";
    int v = start;
    cout << (v + 1) << " ";

    while (v != end)
    {
        v = nextVertex[v][end];
        cout << "-> " << (v + 1) << " ";
    }

    cout << "\nDistance = " << dist[start][end] << "\n";
}

int main()
{
    string file;
    cout << "Enter input file name: ";
    cin >> file;

    ifstream fin(file);

    if (!fin.is_open())
    {
        cerr << "Error: cannot open file!\n";
        return 1;
    }

    fin >> n >> m;

    initializeMatrices();

    for (int i = 0; i < m; i++)
    {
        int v, u, w;
        fin >> v >> u >> w;

        v--; u--;

        if (w < dist[v][u])
        {
            dist[v][u] = w;
            nextVertex[v][u] = u;
        }
    }

    fin.close();

    floydWarshall();
    printMatrix();

    int s, t;
    cout << "\nEnter start vertex: ";
    cin >> s;
    cout << "Enter end vertex: ";
    cin >> t;

    s--; t--;
    cout << "\n";
    printPath(s, t);

    return 0;
}
