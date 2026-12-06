//1.创建二叉树A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))
//2.求二叉树的结点个数和叶子结点个数 A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))
#include <iostream>
#include <cstdlib>
using namespace std;

typedef char ElemType;

typedef struct Node{
    ElemType data;
    struct Node *lchild,*rchild;
}BTNode;
// 根据先序和中序序列创建二叉树
BTNode *CreateTree(char *pre,char *in,int n){
    BTNode *b;
    char r,*p;//r为根的值，p为遍历的指针
    int k;
    if (n<=0){
        return NULL;
    }
    r=*pre;//先序的第一个元素=根结点
    b=(BTNode*)malloc(sizeof(BTNode));
    b->data=r;//赋值根结点数据
    for(p=in;p<in+n;p++){//初始p指向中序的第一个元素
        if(*p==r)break;//找到了根r，跳出循环
    }
        k=p-in;//左孩子个数=p-中序起始位置
        //递归
        b->lchild=CreateTree(pre+1,in,k);
        b->rchild=CreateTree(pre+k+1,p+1,n-k-1);
        return b;
    
}

// 求二叉树结点个数
int NodeCount(BTNode *T) {
    if (T == NULL) {
        return 0;
    }
    return 1 + NodeCount(T->lchild) + NodeCount(T->rchild);
}

// 求叶子结点个数
int LeafCount(BTNode *T) {
    if (T == NULL) {
        return 0;
    }
    if (T->lchild == NULL && T->rchild == NULL) {
        return 1;
    }

    return LeafCount(T->lchild) + LeafCount(T->rchild);
}
int main(){
    char *pre = "ABDEHJKLMNCFGI";
    char *in = "DBJHLKMNEAFCGI";
    int n = 14;
    BTNode *T = CreateTree(pre, in, n);
    cout << "结点总数：" << NodeCount(T) << endl;
    cout << "叶子结点数：" << LeafCount(T) << endl;
    return 0;
}