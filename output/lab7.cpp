//1、二叉树的中序遍历（递归）:A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))
#include <iostream>
#include<cstdlib>
using namespace std;

//定义二叉树
typedef struct TreeNode{
    char data;
    struct TreeNode* lchild,* rchild;
} TreeNode;
//构造二叉树(先序+中序)
TreeNode* creatTree(char *pre,char *in,int n){//n为节点数
    TreeNode *b;
    char *p;
    int k;
    if (n<=0) return NULL;
    // 创建根节点
    b=(TreeNode*)malloc(sizeof(TreeNode));
    b->data=*pre;// 根节点=先序遍历的头
    for(p=in;p<in+n;p++){
        if(*p==*pre){
            break;
        }
    }
    k=p-in; // 左子树的节点数
    b->lchild=creatTree(pre+1,in,k);
    b->rchild=creatTree(pre+k+1,in+k+1,n-k-1);
    return b;
}
//中序遍历（递归）
void InOrder(TreeNode* b){
    if(b!=NULL){
        InOrder(b->lchild);
        cout<<b->data<<" ";
        InOrder(b->rchild);
    }
}
//2、：求二叉树中从根结点到叶子结点的路径
//定义一个辅助栈
#define MaxSize 100
typedef TreeNode* ElemType;
typedef struct{
    ElemType data[MaxSize];// 栈中存储的是二叉树节点指针,不是结点的值，这样才能检索到对应的结点
    int top;
}Stack;
// 初始化栈
void InitStack(Stack*&s){
    s=(Stack*)malloc(sizeof(Stack));
    s->top=-1;
}
//入栈
bool Push(Stack*&s,ElemType e){
    if(s->top==MaxSize-1) return false;
    else{
        s->top++;
        s->data[s->top]=e;
        return true;
    }
}
//出栈
bool Pop(Stack*&s,ElemType &e){
    if(s->top==-1) return false;
    else{
        e=s->data[s->top];
        s->top--;
        return true;
    }
}
//取栈顶
bool GetTop(Stack*&s,ElemType &e){
    if(s->top==-1) return false;
    e=s->data[s->top];
    return true;
}
//路径
void FindPath(TreeNode* b){
    Stack *s;
    InitStack(s);
    TreeNode *p=b;// 当前节点指针最初指向根节点
    TreeNode *pre=NULL; // 记录上一个访问的节点, 用于判断右子树是否已经访问过
    
    while(p!=NULL||s->top!=-1){
        //左子树全部入栈
        while(p!=NULL){
            Push(s,p);
            p=p->lchild;
        }
        //左子树到头了，接下来判断栈顶结点如何处理
        TreeNode *top;
        GetTop(s,top);
   
        //叶子结点：输出栈中从根到叶子的路径
        if(top->lchild == NULL && top->rchild == NULL) {
            for(int i=0;i<=s->top;i++){
                cout<<s->data[i]->data<<" ";
            }
            cout << endl;
        }


        //右子树存在且未被访问过->转向右子树，继续遍历
        if(top->rchild!=NULL&&top->rchild!=pre){
            p=top->rchild;
        }
        //否则左右子树都处理完了，弹出栈顶结点，并把它记为 pre。
        else{
            Pop(s,top);
            pre=top;
        }       
    }
    free(s);
}

int main(){
    // 对应题目中的二叉树：
    // A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))
    char pre[] = "ABDEHJKLMNCFGI";
    char in[]  = "DBJHLKMNEAFCGI";
    int n=14;

    TreeNode* t=creatTree(pre,in,n);
    cout<<"中序遍历结果：" << endl;
    InOrder(t);
    cout << endl;

    cout << "根结点到叶子结点的路径：" << endl;
    FindPath(t);
    return 0;
}