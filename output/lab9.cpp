//1、建立带权图的邻接表，并输出
#include<iostream>
#include<cstdlib>
using namespace std;

//定义
#define MAXV 100
//边结点类型
typedef struct EdgeNode{
    int x;
    struct EdgeNode *next;
    int weight;
}EdgeNode;
//头结点类型
typedef struct VNode{
    int data;
    EdgeNode *first;
}VNode;
//邻接表类型定义
typedef struct{
    VNode adjlist[MAXV];
    int n,e;
}AdjGraph;

//创建带权有向邻接表
void CreateAdj(AdjGraph *&G){
    EdgeNode *p;
    int i;
    G=(AdjGraph*)malloc(sizeof(AdjGraph));
    G->n=6;
    G->e=10;
    int edge[10][3]={ // 10条边，每条边:{起点终点,权重}
        {0,1,5},
        {0,3,7},
        {0,5,3},
        {1,2,4},
        {2,0,8},
        {2,5,9},
        {3,2,5},
        {3,5,6},
        {4,3,5},
        {5,4,1}
    };
    //初始化顶点
    for(i=0;i<=G->n;i++){
        G->adjlist[i].data=i;
        G->adjlist[i].first=NULL;
    }
    for(int i=0;i<G->e;i++){
        p=(EdgeNode*)malloc(sizeof(EdgeNode));
        int u=edge[i][0], v=edge[i][1], w=edge[i][2];//起点u､终点v 和权值w
        p->x=v; p->weight=w;                 
        p->next=G->adjlist[u].first;         
        G->adjlist[u].first=p;           
    }
}
//输出邻接表
void DispAdj(AdjGraph *G){
    EdgeNode *p;
    for(int i=0;i<G->n;i++){
        cout<<G->adjlist[i].data<<":";
        p=G->adjlist[i].first;
        while(p!=NULL){
            cout<<p->x<<"("<<p->weight<<") ";
            p=p->next;
        }
        cout<<endl;
    }
}

//2.DFS递归函数
bool visited[MAXV];
void DFS(AdjGraph *G,int i){
    EdgeNode *p;
    int j;
    visited[i]=1;
    cout<<G->adjlist[i].data<<" ";
    p=G->adjlist[i].first;
    while(p!=NULL){
        j=p->x;
        if(visited[j]==0){
            DFS(G,j);
        }
        p=p->next;
    }
}

int main(){
    AdjGraph *G;
    CreateAdj(G);
    DispAdj(G);
    DFS(G,0);
    return 0;
}