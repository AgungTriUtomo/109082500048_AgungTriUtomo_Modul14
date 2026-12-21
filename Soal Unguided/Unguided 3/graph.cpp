#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = NULL;
    return E;
}

// insert node di akhir list node
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

// menambah edge di akhir list edge milik N
static void AddEdgeLast(adrNode N, adrNode Tujuan) {
    adrEdge E = AllocateEdge(Tujuan);
    if (N->firstEdge == NULL) {
        N->firstEdge = E;
    } else {
        adrEdge Q = N->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

// graph tidak berarah: edge dibuat dua arah
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        AddEdgeLast(N1, N2);
        AddEdgeLast(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// BFS memakai queue (array sederhana)
void PrintBFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) return;

    adrNode queue[100];
    int head = 0, tail = 0;

    N->visited = 1;
    queue[tail++] = N;

    while (head < tail) {
        adrNode X = queue[head++];
        cout << X->info << " ";
        adrEdge E = X->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                queue[tail++] = E->Node;
            }
            E = E->Next;
        }
    }
    cout << endl;
}
