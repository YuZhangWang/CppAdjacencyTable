/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:41:24
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;
#define MAX 100

typedef struct Arcnode
{
    int Adjvex;
    int Info;
    Arcnode* Nextarc;
} Arcnode;

typedef struct
{
    char Data;
    Arcnode* Firstarc;
} Box;

class Graph
{
    Box Adj[MAX];
    int N, E;

public:
    void Create();        // 创建图，m个结点，k条边
    int Locatex(char X);  // 定位结点位置
    void Degree();        // 计算结点的边数
    void Addarc();        // 增加一条边
    void Deletearc();     // 删除一条边
    void Deletenode();    // 删除一个结点
};

void Graph::Create()
{
    int M = 0, K = 0;
    cout << "请输入生成图的结点数和边数:" << endl;
    cin >> M >> K;

    cout << "请输入结点处的数据:" << endl;
    for (int I = 0; I < M; I++)
    {
        cin >> Adj[I].Data;
        Adj[I].Firstarc = NULL;
    }
    N = M;
    E = K;

    char U = '0', V = '0';
    int H = 0, T = 0, W = 0;
    Arcnode* P;

    cout << "请输入结点以及权值:" << endl;
    for (int I = 0; I < K; I++)
    {
        cin >> U >> V >> W;
        H = Locatex(U);
        T = Locatex(V);

        P = new Arcnode;
        P->Adjvex = T;
        P->Info = W;

        P->Nextarc = Adj[H].Firstarc;
        Adj[H].Firstarc = P;
    }
}

int Graph::Locatex(char X)
{
    for (int I = 0; I < N; I++)
    {
        if (X == Adj[I].Data)
        {
            return I;
        }
    }
    return -1;
}

void Graph::Degree()
{
    char X;
    int H = 0;
    while (1)
    {
        cout << "请输入需要计算边数的结点:" << endl;
        cin >> X;
        H = Locatex(X);
        if (H == -1)
        {
            cout << "不存在该点" << endl;
        }
        else
        {
            break;
        }
    }

    Arcnode* P = Adj[H].Firstarc;
    int Count = 0;
    while (P)
    {
        Count++;
        P = P->Nextarc;
    }
    cout << "该点的边数为:" << endl << Count << endl;
}

void Graph::Addarc()
{
    char U = '0', V = '0', W = '0';
    cout << "请输入添加边对应结点以及权值:" << endl;
    cin >> U >> V >> W;
    int H = Locatex(U), T = Locatex(V);
    if (H == -1)
    {
        Adj[N].Data = U;
        Adj[N].Firstarc = NULL;
        H = N;
        N++;
    }
    if (T == -1)
    {
        Adj[N].Data = V;
        Adj[N].Firstarc = NULL;
        T = N;
        N++;
    }

    Arcnode* P = new Arcnode;
    P->Adjvex = T;
    P->Info = W;
    P->Nextarc = Adj[H].Firstarc;
    Adj[H].Firstarc = P;
    E++;
}

void Graph::Deletearc()
{
    char U = '0', V = '0';
    int H = 0, T = 0;
    while (1)
    {
        cout << "请输入删除边的两个结点:" << endl;
        cin >> U >> V;
        H = Locatex(U);
        T = Locatex(V);
        if (H == -1 || T == -1)
        {
            cout << "不存在这条边" << endl;
        }
        else
        {
            break;
        }
    }

    Arcnode* Pr = new Arcnode;
    Arcnode* P = new Arcnode;
    Pr = Adj[H].Firstarc;
    P = Pr->Nextarc;
    while (P->Adjvex != T)
    {
        Pr = P;
        P = P->Nextarc;
    }
    Pr->Nextarc = P->Nextarc;
    delete P;
    E--;
}

void Graph::Deletenode()
{
    char U = '0';
    int H = 0;
    while (1)
    {
        cout << "请输入需要删除的结点:" << endl;
        cin >> U;
        H = Locatex(U);
        if (H == -1)
        {
            cout << "不存在这个点" << endl;
        }
        else
        {
            break;
        }
    }

    for (int I = 0, J = H; I < N - H - 1; J++, I++)
    {
        Adj[J] = Adj[J + 1];
    }
    N--;

    for (int I = 0; I < N; I++)
    {
        Arcnode* Pr = new Arcnode;
        Arcnode* P = new Arcnode;
        if (Adj[I].Firstarc)
        {
            Pr = Adj[I].Firstarc;
            P = Pr->Nextarc;
            while (P->Adjvex != H)
            {
                Pr = P;
                P = P->Nextarc;
            }
            Pr->Nextarc = P->Nextarc;
            delete P;
            E--;
        }
        else
        {
            continue;
        }
    }
}

int main()
{
    Graph G;

    G.Create();
    G.Degree();

    G.Addarc();
    G.Degree();

    G.Deletearc();
    G.Degree();

    G.Deletenode();
    G.Degree();
    return 0;
}