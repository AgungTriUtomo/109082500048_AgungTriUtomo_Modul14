#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== Isi Graph (node : tetangga) ===" << endl;
    PrintInfoGraph(G);

    cout << endl << "=== Penelusuran DFS dari A ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    return 0;
}
