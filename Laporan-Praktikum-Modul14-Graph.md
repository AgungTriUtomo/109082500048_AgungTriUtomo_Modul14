# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1>
<p align="center"> AGung Tri Utomo - 109082500048</p>

## Dasar Teori

### A. Pengertian dan Jenis Graph<br/>
Graph adalah kumpulan titik yang disebut node (vertex) dan garis penghubung yang disebut edge. Secara sederhana, graph dipakai untuk menggambarkan hubungan antar benda, misalnya hubungan antara tempat kost dan Common Lab yang dihubungkan oleh sebuah jalan. Dalam dunia program, graph dipakai untuk menjaga keterkaitan sebuah data dengan data yang lain, di mana setiap data dijadikan sebuah node [1].

#### 1. Graph Berarah (Directed Graph)
Graph berarah adalah graph yang setiap edge-nya punya arah [1]. Kalau node A terhubung ke node B, belum tentu node B terhubung ke node A. Contohnya jalan satu arah.

#### 2. Graph Tidak Berarah (Undirected Graph)
Graph tidak berarah adalah graph yang edge-nya tidak punya arah [1]. Kalau A terhubung ke B, otomatis B juga terhubung ke A, seperti jalan dua arah. Dua node disebut bertetangga jika dihubungkan langsung oleh satu edge.

### B. Representasi Graph<br/>
Agar graph bisa disimpan di dalam program, ada dua cara yang umum dipakai.

#### 1. Array 2 Dimensi (Matriks Ketetanggaan)
Graph disimpan dalam tabel berukuran n x n, dengan n adalah jumlah node. Isi tabel 1 berarti dua node bertetangga dan 0 berarti tidak bertetangga. Cara ini mudah dibuat, tetapi ukuran tabelnya tetap.

#### 2. Multi Linked List
Graph disimpan dalam bentuk linked list bertingkat. Satu list berisi daftar node, lalu setiap node punya list lagi yang berisi daftar tetangganya. Graph dapat disimpan dalam senarai berkait (linked list) seperti ini [1]. Keuntungannya, jumlah node dan edge bisa bertambah kapan saja karena sifat list yang dinamis. Cara inilah yang dipakai pada praktikum ini.

### C. Penelusuran Graph<br/>
Penelusuran (traversal) adalah cara mengunjungi semua node dalam graph satu per satu.

#### 1. Breadth First Search (BFS)
BFS menelusuri graph lapis demi lapis, yaitu semua tetangga terdekat dikunjungi dulu sebelum pindah ke lapisan berikutnya [2]. BFS memakai struktur data queue (antrian), dan karena harus menyimpan semua node dalam satu lapisan, BFS bisa memakan memori lebih besar pada graph yang besar [3]. BFS cocok untuk mencari lintasan terpendek pada graph yang tidak berbobot [2].

#### 2. Depth First Search (DFS)
DFS menelusuri satu cabang sedalam mungkin, lalu kembali (backtrack) untuk memeriksa cabang yang lain [2]. DFS memakai stack atau rekursi dan umumnya memakai memori lebih sedikit daripada BFS, tetapi belum tentu menemukan lintasan terpendek [3].

## Guided 

### 1. graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
graph.h mendefinisikan struktur graph berbasis multi linked list dengan infoGraph bertipe char, simpul ElmNode (info, visited, firstEdge, Next), sisi ElmEdge (Node, Next), dan Graph (First), lengkap dengan prototipe fungsi pembuatan graph, alokasi node/edge, penyisipan, pencarian, penghubungan/pemutusan edge, penghapusan node, pencetakan informasi graph, reset status kunjungan, serta penelusuran BFS dan DFS.

### 2. graph.cpp
``c
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```
graph.cpp mengimplementasikan undirected graph berbasis multi linked list dengan operasi pembuatan graph, alokasi/penyisipan/pencarian node, penghubungan dan pemutusan edge dua arah, penghapusan node beserta seluruh edge terkait, pencetakan daftar ketetanggaan, reset status visited, serta penelusuran BFS (std::queue) dan DFS (std::stack).

 ***3. main.cpp***
```c++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
    
}
main.cpp menguji implementasi undirected graph pada node 'A' hingga 'F' dengan menghubungkan beberapa sisi, menampilkan daftar ketetanggaan (adjacency list), menjalankan traversal BFS dan DFS dari 'A', menghapus node 'E', lalu memverifikasi kembali kondisi graph serta hasil traversal setelah penghapusan.
```
### Unguided 

### 1. Membuat ADT Graph tidak berarah pada file "graph.h", mengimplementasikannya pada "graph.cpp", dan mencobanya pada "main.cpp"

**graph.h**
```C++
#ifndef GRAPH_H_INCLUDE
#define GRAPH_H_INCLUDE

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

// fungsi bantu
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
adrNode FindNode(Graph G, infoGraph X);

#endif
```
**graph.cpp**
```C++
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
```

**main.cpp**
```C++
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

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/AgungTriUtomo/109082500048_AgungTriUtomo_Modul14/blob/main/Output%20Unguided/OutputUnguided1.png)


Penjelasan Unguided 1:

Program ini membuat graph tidak berarah dengan 8 node (A sampai H) sesuai gambar pada soal. Graph disimpan dengan multi linked list: satu list berisi node (`ElmNode`), dan setiap node punya list edge (`ElmEdge`) yang berisi tetangganya.

1. `CreateGraph` mengosongkan graph dengan membuat `first` bernilai `NULL`.
2. `InsertNode` menambah node baru di akhir list node.
3. `ConnectNode` menghubungkan dua node. Karena graph ini tidak berarah, edge dibuat dua kali: N1 ke N2 dan N2 ke N1. Itu sebabnya A punya tetangga B, dan B juga punya tetangga A.
4. `PrintInfoGraph` mencetak setiap node beserta daftar tetangganya.

### 2. Membuat prosedur untuk menampilkan hasil penelusuran DFS: `PrintDFS (Graph G, adrNode N)`

Tambahkan deklarasi ini pada **graph.h**:
```C++
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
```

Tambahkan kode ini pada **graph.cpp**:
```C++
// mengembalikan semua node menjadi belum dikunjungi
void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// DFS rekursif
static void DFS(adrNode N) {
    if (N == NULL || N->visited == 1) return;
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFS(N);
    cout << endl;
}
```

Tambahkan pemanggilan ini pada **main.cpp** (sebelum `return 0;`):
```C++
    cout << endl << "=== Penelusuran DFS dari A ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));
```
### Output Unguided 2 :

##### Output 1
##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/AgungTriUtomo/109082500048_AgungTriUtomo_Modul14/blob/main/Output%20Unguided/OutputUnguided2.png)

Tulisan yang muncul di layar:
```
=== Penelusuran DFS dari A ===
A B D H E F C G 
```

Penjelasan Unguided 2:

DFS (Depth First Search) berjalan sedalam mungkin dulu sebelum kembali. Dari node awal A, program mengunjungi tetangga pertama (B), lalu tetangga pertama B yang belum dikunjungi (D), lalu H. Dari H, program kembali naik ke B untuk mencari cabang lain (E), kemudian kembali ke A dan lanjut ke C, F, dan G.

Cara kerjanya:
1. Tandai node sekarang sebagai sudah dikunjungi (`visited = 1`), lalu cetak.
2. Lihat semua tetangganya. Jika ada yang belum dikunjungi, panggil `DFS` lagi untuk tetangga itu (rekursif).
3. `ResetVisited` dipanggil di awal supaya penelusuran selalu mulai dari kondisi bersih.

Tanda `visited` penting agar node tidak dikunjungi dua kali, sebab pada graph tidak berarah node H bisa dicapai dari beberapa arah. Urutan hasil `A B D H E F C G` sama dengan urutan DFS pada modul.

### 3. Membuat prosedur untuk menampilkan hasil penelusuran BFS: `PrintBFS (Graph G, adrNode N)`

> Catatan: pada soal modul tertulis "penelusuran DFS", tetapi nama prosedurnya `PrintBFS`, jadi yang dikerjakan adalah penelusuran BFS.

Tambahkan deklarasi ini pada **graph.h**:
```C++
void PrintBFS(Graph G, adrNode N);
```

Tambahkan kode ini pada **graph.cpp**:
```C++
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
```

Tambahkan pemanggilan ini pada **main.cpp** (sebelum `return 0;`):
```C++
    cout << endl << "=== Penelusuran BFS dari A ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));
```
### Output Unguided 3 :

##### Output 1
##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/AgungTriUtomo/109082500048_AgungTriUtomo_Modul14/blob/main/Output%20Unguided/OutputUnguided3.png)

Tulisan yang muncul di layar:
```
=== Penelusuran BFS dari A ===
A B C D E F G H 
```

Penjelasan Unguided 3:

BFS (Breadth First Search) berjalan lapis demi lapis. Mulai dari A, program mengunjungi semua tetangga A dulu (B dan C), baru lanjut ke tetangga dari B dan C (D, E, F, G), dan terakhir H.

Cara kerjanya memakai queue (antrian, siapa masuk duluan keluar duluan):
1. Masukkan node awal ke queue dan tandai sudah dikunjungi.
2. Ambil node paling depan dari queue, cetak, lalu masukkan semua tetangganya yang belum dikunjungi ke belakang queue.
3. Ulangi sampai queue kosong.

Node ditandai `visited` saat dimasukkan ke queue, bukan saat diambil, supaya satu node tidak masuk antrian dua kali. Urutan hasil `A B C D E F G H` sama dengan urutan BFS pada modul.

## Kesimpulan
Dari praktikum ini dapat disimpulkan bahwa graph bisa disimpan dengan multi linked list, yaitu satu list untuk node dan satu list lagi di tiap node untuk tetangganya. Cara ini fleksibel karena node dan edge bisa ditambah kapan saja tanpa batas ukuran tabel. Pada graph tidak berarah, setiap hubungan harus dibuat dua arah. Untuk menelusuri graph dipakai BFS yang berjalan per lapisan dengan queue, dan DFS yang berjalan sedalam mungkin dengan rekursi (stack). Pada graph yang sama, BFS menghasilkan urutan `A B C D E F G H` sedangkan DFS menghasilkan `A B D H E F C G`, sehingga urutan kunjungan keduanya berbeda.

## Referensi
[1] Himawan, B., Maulana, D., Amelia, V., Hidayat, T. (2008). "Implementasi Graf dalam Penyimpanan Data Struktur Bangunan". Seminar Nasional Aplikasi Teknologi Informasi (SNATI 2008), Yogyakarta, ISSN 1907-5022. Diakses melalui https://journal.uii.ac.id/Snati/article/download/553/477/542.
<br>[2] Budianto, J. K. (2025). "Studi Implementasi BFS dan DFS dalam Penentuan Jalur Ambulans pada Simulasi Peta Kota Bandung ke Rumah Sakit Terdekat". Makalah IF2211 Strategi Algoritma, Semester II Tahun 2024/2025. Bandung: Institut Teknologi Bandung. Diakses melalui https://informatika.stei.itb.ac.id/~rinaldi.munir/Stmik/2024-2025/Makalah2025/Makalah-IF2211-Strategi-Algoritma-2025%20(13).pdf.
<br>[3] Yansen, S. H. (2025). "Use of BFS and DFS Algorithms for Solving the Rescue Plan Puzzle Toy". Makalah IF2211 Strategi Algoritma, Semester II Tahun 2024/2025. Bandung: Institut Teknologi Bandung. Diakses melalui https://informatika.stei.itb.ac.id/~rinaldi.munir/Stmik/2024-2025/Makalah2025/Makalah-IF2211-Strategi-Algoritma-2025%20(178).pdf.
