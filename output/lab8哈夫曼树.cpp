//实验1、(1)从键盘输入n个叶结点的字符及其权值,按哈夫曼算法构造哈夫曼树；
//(2)生成并输出每个字符对应的哈夫曼编码；
//(3)计算并输出哈夫曼树的带权路径长度 WPL。

#include <iostream>
#include<cstdlib>
using namespace std;

//定义哈夫曼树节点
typedef struct HTNode{
    char data;
    int weight;
    int parent;               // 双亲结点下标
    int lchild;               // 左孩子下标
    int rchild;  
} HTNode;

// 哈夫曼编码
typedef struct {
    char cd[100];               // 存放当前结点的哈夫曼编码
    int start;                // 编码起始下标
} HCode;

//哈夫曼算法构造哈夫曼树
void CreateHT(HTNode ht[], int n0) {
    int i, k, lnode, rnode;
    int min1, min2;

    // 所有结点的双亲、左右孩子下标初始化为 -1
    for (i = 0; i < 2 * n0 - 1; ++i) {
        ht[i].parent = -1;
        ht[i].lchild = -1;
        ht[i].rchild = -1;
    }

    // 构造 n0-1 个分支结点
    for (i = n0; i <= 2 * n0 - 2; ++i) {
        min1 = min2 = 32767;
        lnode = rnode = -1;

        // 在尚未构造双亲的结点中找两个权值最小的结点
        for (k = 0; k <= i - 1; ++k) {
            if (ht[k].parent == -1) {
                if (ht[k].weight < min1) {
                    min2 = min1;
                    rnode = lnode;
                    min1 = ht[k].weight;
                    lnode = k;
                } else if (ht[k].weight < min2) {
                    min2 = ht[k].weight;
                    rnode = k;
                }
            }
        }

        // 合并两个最小权值结点，生成新的双亲结点
        ht[i].weight = ht[lnode].weight + ht[rnode].weight;
        ht[i].lchild = lnode;
        ht[i].rchild = rnode;
        ht[lnode].parent = i;
        ht[rnode].parent = i;
    }
}
// 根据哈夫曼树生成每个叶子结点的编码
void CreateHCode(HTNode ht[], HCode hcd[], int n0) {
    int i, c, f;
    HCode hc;
    //逐个处理每个叶子结点ht[i]
    for (i = 0; i < n0; ++i) {
        hc.start = n0;//编码起始位置在n0
        c = i;//c为当前结点下标
        f = ht[i].parent;//f为c的父结点下标
        // 从叶子向根回溯：左分支记 0，右分支记 1
        while (f != -1) {//走到根了
            if (ht[f].lchild == c) {
                hc.cd[hc.start--] = '0';//左孩子写0(先把字符放进去，再把start往左挪一个)
            } else {
                hc.cd[hc.start--] = '1';
            }
            c = f;
            f = ht[f].parent;//往上爬一层
        }
        hc.start++;
        hcd[i] = hc;
    }
}

int main(){
    int n;
    cout << "请输入叶子结点个数：";
    cin >> n;
    HTNode ht[2 * n - 1];
    HCode hcd[n];

    cout << "请输入" << n << "个字符及对应权值：" << endl;
    for (int i = 0; i < n; ++i) {
        cin >> ht[i].data >> ht[i].weight;
    }
    CreateHT(ht, n);
    CreateHCode(ht, hcd, n);
    cout << "各字符的哈夫曼编码为：" << endl;

    double wpl = 0;

    for (int i = 0; i < n; ++i) {
        cout << ht[i].data << "：";

        for (int j = hcd[i].start; j <= n; ++j) {
            cout << hcd[i].cd[j];
        }
        cout << endl;

        int codeLength = n - hcd[i].start + 1;
        wpl += ht[i].weight * codeLength;
    }

    cout << "带权路径长度 WPL = " << wpl << endl;
    return 0;
}