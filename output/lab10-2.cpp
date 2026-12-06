//某校园有多栋建筑需要铺设网络光纤。任意两栋建筑之间若允许布线，则有一个建设成本。现要求选择若干条线路，使所有建筑连通，且总建设成本最低；若校园建筑本身无法全部连通，则按连通区域分别给出布线方案
#include <iostream>
#include <vector>
#include <map>
using namespace std;

#define MAXV 100
#define MaxSize 200
#define INF 1000000

//边结构体
typedef struct
{
    int u;      //边起始顶点（建筑编号）
    int v;      //边终止顶点
    int w;      //边权值/布线成本
} Edge;

//邻接矩阵图结构 MatGraph
typedef struct{
    int edges[MAXV][MAXV];
    int e,n;
} MatGraph;

//插入排序：对边按权值升序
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

//Kruskal，vset数组模拟集合，不使用并查集
// 输出参数：selectedEdge保存选中边，out_vset输出最终集合标记数组，消除外部重复计算
void KruskalOrigin(MatGraph g, vector<Edge>& selectedEdge, int out_vset[MAXV])
{
    int i, j, u1, v1, sn1, sn2, k;
    Edge E[MaxSize];
    k = 0;

    //1.提取所有边，只取上三角i<j避免重复边
    for(i = 1; i <= g.n; i++)
    {
        for(j = i+1; j <= g.n; j++)
        {
            if(g.edges[i][j] != INF)
            {
                E[k].u = i;
                E[k].v = j;
                E[k].w = g.edges[i][j];
                k++;
            }
        }
    }
    g.e = k;

    //2.对边按权值从小到大排序
    InsertSort(E, g.e);

    //3.初始化集合数组 vset
    for(i = 1; i <= g.n; i++)
        out_vset[i] = i;

    j = 0;
    //4.依次选取边构造最小生成森林（支持非连通图）
    while(j < g.e)
    {
        u1 = E[j].u;
        v1 = E[j].v;
        sn1 = out_vset[u1];
        sn2 = out_vset[v1];

        if(sn1 != sn2)
        {
            selectedEdge.push_back(E[j]);
            //合并集合，把sn2全部改成sn1
            for(i = 1; i <= g.n; i++)
            {
                if(out_vset[i] == sn2)
                    out_vset[i] = sn1;
            }
        }
        j++;
    }
}

int main()
{
    MatGraph g;
    int n,m;
    //初始化邻接矩阵为无穷大
    cin >> n >> m;
    g.n = n;
    g.e = 0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            g.edges[i][j] = INF;
        }
    }

    //读入m条无向线路
    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        g.edges[u][v] = w;
        g.edges[v][u] = w;
    }

    vector<Edge> selectedEdge;
    int vset[MAXV];
    //调用算法，直接拿到最终vset，不再重复跑算法
    KruskalOrigin(g, selectedEdge, vset);

    //map：根编号 -> {建筑列表，该分量选中边集合，分量总成本}
    map<int, vector<int>> compNode;
    map<int, vector<Edge>> compEdge;
    map<int, int> compSum;

    for(int i=1;i<=n;i++){
        int root = vset[i];
        compNode[root].push_back(i);
    }
    //把选中边分配到对应连通分量
    int totalCost = 0;
    for(auto& e : selectedEdge){
        int root = vset[e.u];
        compEdge[root].push_back(e);
        compSum[root] += e.w;
        totalCost += e.w;
    }

    int compCnt = compNode.size();

    cout<<"所选布线方案："<<endl;
    if(compCnt == 1){
        for(auto& e : selectedEdge){
            cout<<"建筑"<<e.u<<"-建筑"<<e.v<<"："<<e.w<<endl;
        }
        cout<<"\n总成本："<<totalCost<<endl;
        cout<<"线路条数："<<selectedEdge.size()<<endl;
        cout<<"连通性判断：全部建筑连通"<<endl;
    }else{
        int idx = 1;
        for(auto& item : compNode){
            int root = item.first;
            vector<int>& nodes = item.second;
            cout<<"\n分量"<<idx<<"：建筑编号列表 ";
            for(int x : nodes) cout<<x<<" ";
            cout<<"\n所选线路："<<endl;
            for(auto& e : compEdge[root]){
                cout<<"建筑"<<e.u<<"-建筑"<<e.v<<"："<<e.w<<endl;
            }
            cout<<"小计："<<compSum[root]<<endl;
            idx++;
        }
        cout<<"\n总成本："<<totalCost<<endl;
        cout<<"线路条数："<<selectedEdge.size()<<endl;
        cout<<"连通性判断：不连通，共"<<compCnt<<"个连通分量"<<endl;
    }

    return 0;
}
