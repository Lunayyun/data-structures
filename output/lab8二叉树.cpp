//二叉树构造与可视化系统
#include <iostream>
#include<cstdlib>
using namespace std;

//定义二叉树节点
typedef struct BTNode{
    char data;
    BTNode *lchild,*rchild;
} BTNode;

// 校验：字符是否存在串中
bool isContain(char s[], char ch){
    for(int i=0;s[i];i++){
        if(s[i]==ch) return true;
    }
    return false;
}
// 校验：是否有重复字符
int hasRepeat(char s[]) {
    int len = strlen(s);
    for(int i=0;i<len;i++)
        for(int j=i+1;j<len;j++)
            if(s[i]==s[j]) return 1;
    return 0;
}

//中序+后序构造二叉树
BTNode* CreateTree(char *post,char *in,int n){
    BTNode *b;
    char *p;
    int k;
    if(n<=0) return NULL;
    b=(BTNode*)malloc(sizeof(BTNode));
    b->data=post[n-1];
    for(p=in;p<in+n;p++){
        if(*p==post[n-1]) break;
    }
    k=p-in;
    b->lchild=CreateTree(post,in,k);
    b->rchild=CreateTree(post+k,in+k+1,n-k-1);
    return b;   
}
// 先序遍历输出二叉树
void printPreOrder(BTNode *b){
    if(b!=NULL){
        cout << b->data << " ";
        printPreOrder(b->lchild);
        printPreOrder(b->rchild);
    }
}
//非递归层序遍历输出二叉树
//构造辅助队列
typedef int ElemType;
typedef struct qnode{
    ElemType data;
    struct qnode *next;
}DataNode;
typedef struct{
    DataNode *front;
    DataNode *rear;
}LinkQueue;

void LevelOrder(BTNode *b){
    LinkQueue *q;
    q=(LinkQueue*)malloc(sizeof(LinkQueue));
    BTNode *p;
    enQueue(q,b);//根节点入队
    while(!QueueEmpty(q)){
        deQueue(q,p);//非空则出队
        cout << p->data << " ";
        if(p->lchild) enQueue(q,p->lchild);//左子节点入队
        if(p->rchild) enQueue(q,p->rchild);//右子节点入队
    }
}




    