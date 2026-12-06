//kruscal算法实现下图的最小生成树
#include <iostream>
#include<cstdlib>
using namespace std;
#define MAXV 100
#define MaxSize 100
#define INF 1000000

//边结构体
typedef struct
{
    int u;      //边起始顶点
    int v;      //边终止顶点
    int w;      //边权值
} Edge;

//邻接矩阵图结构 MatGraph
typedef struct{
    int edges[MAXV][MAXV];
    int e,n;
} MatGraph;

void InsertSort(Edge E[], int n){
    Edge tmp;

    for(int i=1;i<n;i++){
        tmp = E[i];
        int j = i - 1;
        while(j >= 0 && E[j].w > tmp.w)
        {
            E[j+1] = E[j];
            j--;
        }
        E[j+1] = tmp;
    }
}
void KruskalOrigin(MatGraph g)
{
    int i, j, u1, v1, sn1, sn2, k;
    int vset[MAXV];
    Edge E[MaxSize];
    k = 0;

    //1.提取所有边
    //双重循环遍历邻接矩阵
    for(i = 0; i < g.n; i++)
    {
        for(j = 0; j < g.n; j++)
        {
            if(g.edges[i][j] != 0 && g.edges[i][j] != INF)
            {
                E[k].u = i;//起始顶点
                E[k].v = j;//终止顶点
                E[k].w = g.edges[i][j];//权值
                k++;
            }
        }
    }
    g.e = k;//更新图的边数

    //2.对边按权值从小到大排序
    InsertSort(E, g.e);

    //3.初始化集合数组 vset
    for(i = 0; i < g.n; i++)
        vset[i] = i;

    k = 1;      //已经选择的边数目
    j = 0;      //E中边数组下标，从第0条（权最小）开始取
    
    //3.依次选取边构造最小生成树
    while(k < g.n && j < g.e)
    {
        u1 = E[j].u;
        v1 = E[j].v;
        sn1 = vset[u1];
        sn2 = vset[v1];

        if(sn1 != sn2) //判断是否会产生环路(不在同一集合，选这条边
        {
            cout<< "(" << u1 << "," << v1 << "):" << E[j].w << endl;
            k++;
            //合并集合，把sn2全部改成sn1
            for(i = 0; i < g.n; i++)
            {
                if(vset[i] == sn2)
                    vset[i] = sn1;
            }
        }
        j++;
    }
}
void CreateTestGraph(MatGraph *g)
{
    g->n = 6;
    g->e = 0;
    ////邻接矩阵全部初始化为无穷大
    for(int i = 0; i < g->n; i++)
    {
        for(int j = 0; j < g->n; j++)
        {
            g->edges[i][j] = INF;
        }
    }
    //赋值邻接矩阵的边权值（双向）
    g->edges[0][1] = 5; g->edges[1][0] = 5;
    g->edges[0][5] = 3; g->edges[5][0] = 3;
    g->edges[0][3] = 7; g->edges[3][0] = 7;

    g->edges[1][2] = 4; g->edges[2][1] = 4;

    g->edges[2][0] = 8; g->edges[0][2] = 8;
    g->edges[2][3] = 5; g->edges[3][2] = 5;
    g->edges[2][5] = 9; g->edges[5][2] = 9;

    g->edges[3][5] = 6; g->edges[5][3] = 6;

    g->edges[4][5] = 1; g->edges[5][4] = 1;
    g->edges[4][3] = 5; g->edges[3][4] = 5;
}

int main()
{
    MatGraph g;
    CreateTestGraph(&g);
    KruskalOrigin(g);
    return 0;
}