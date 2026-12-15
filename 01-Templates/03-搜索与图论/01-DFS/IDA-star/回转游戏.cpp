// 题目：给定一个#形棋盘，数字1、2、3各有8个，每次可通过A~H操作将对应的
// 长度为7的行或列沿箭头方向循环移动一格，求使中央8个格子数字相同的最少操作序列。
// 图例（[]表示中央8个格子）：
//            A     B
//            ↑     ↑
//            1     1
//            1     1
// H <- 3  2 [3][2][3] 1  3 -> C
//           [2]   [2]
// G <- 3  1 [2][2][2] 3  1 -> D
//            2     1
//            3     3
//            ↓     ↓
//            F     E
// 例如：依次执行A、C，中央8个格子的数字均变为2。
// 输出最短操作序列及最终中央数字，无需操作则输出"No moves needed"。


//思路：IDA*，本题的存图和操作都可以打表（就是给每个位置一个编号），A-H操作也分别编号0-7
//             0     1         
                           
//             0     1                            
//             2     3                            
// 7    4  5   6  7  8   9   10      2             
//             11    12                     
// 6    13 14  15 16 17  18  19      3                         
//             20    21                              
//             22    23     
                                     
//             5      4                   
//估价函数：中间8个数每次操作只会改变1个数，所以返回8-最多的数的个数
int g[24];
int path[100];
int middle[8]={6,7,8,12,17,16,15,11};//中间8个数
int opposite[8]={5,4,7,6,1,0,3,2};//A-H的相反操作编号

int f(int middle[])
{
    int sum[4]={0};
    for(int i=0;i<8;i++) sum[g[middle[i]]]++;
    int mx=sum[1];
    if(sum[2]>mx) mx=sum[2];
    if(sum[3]>mx) mx=sum[3];
    return 8-mx;
}

int op[8][7]={
    {0,2,6,11,15,20,22},
    {1,3,8,12,17,21,23},
    {10,9,8,7,6,5,4},
    {19,18,17,16,15,14,13},
    {23,21,17,12,8,3,1},
    {22,20,15,11,6,2,0},
    {13,14,15,16,17,18,19},
    {4,5,6,7,8,9,10}
};
void operate(int x)
{
    int t=g[op[x][0]];//这里应该保存数值，而不是编号！！！
    for(int i=0;i<6;i++) g[op[x][i]]=g[op[x][i+1]];
    g[op[x][6]]=t;
}

bool dfs(int u,int depth,int last)//(接下来第u次操作,最大深度,上一次操作)
{
    if(u-1+f(middle)>depth) return false;//迭代加深剪枝+启发式剪枝
    if(f(middle)==0) return true;//终点

    for(int i=0;i<8;i++)//8种操作
    {
        if(opposite[i]!=last)//连续执行两个相反操作没有意义（最优性剪枝），last=-1不冲突
        {
            operate(i);
            path[u]=i;//别忘记赋值！！！
            if(dfs(u+1,depth,i)) return true;
            operate(opposite[i]);
        }
    }
    return false;
}

int main()
{
    while(cin >> g[0],g[0])
    {
        for(int i=1;i<24;i++) cin >> g[i];

        int depth=0;
        while(!dfs(1,depth,-1)) depth++;
        if(depth==0) cout << "No moves needed\n";
        else 
        {
            for(int i=1;i<=depth;i++) cout << (char)(path[i]+'A');
            cout << '\n';
        }
        cout << g[6] << '\n';
    }

    return 0;
}