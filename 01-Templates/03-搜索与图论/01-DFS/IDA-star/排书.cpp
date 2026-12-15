// 题目：给定1~n的任意排列，每次可抽取连续的一段并插入其他位置，
// 求将其变为升序排列的最少操作次数，若次数≥5，则输出"5 or more"。

//估价函数<=真实值
//IDA*：迭代加深+启发估计剪枝

//思路：
//每轮暴力枚举要移动的连续区间长度、连续区间起点，放到k后面
//估价函数：
//最终序列是1-n，每个点的后继都是正确的，当前序列后继不正确的点的个数为total，
//因为每次操作改动3个点的后继，所以至少还需要total/3向上取整次操作
const int N =16;
int T,n;
int a[N];
int b[5][N];

int f(int a[])
{
    int total=0;
    for(int i=1;i<=n-1;i++)
    {
        if(a[i+1]!=a[i]+1) total++;
    }
    return (total+2)/3;
}

bool dfs(int u,int depth)//(接下来第u轮,最大深度)
{
    if(u-1+f(a)>depth) return false;//启发剪枝+迭代加深剪枝，这里是depth，不是5！！！
    if(f(a)==0) return true;//终点

    for(int len=1;len<=n;len++)//长度
    {
        for(int l=1;l+len-1<=n;l++)//起点
        {
            int r=l+len-1;
            for(int k=r+1;k<=n;k++)//目标点，只要考虑连续区间放后面就行了，放前面会有重复（相当于把前面交换的区间放后面）
            {
                memcpy(b[u],a,sizeof(a));//引入辅助数组
                
                //两区间交换操作：1,2,3,...,l,...,r,...,k,...,n
                for(int i=r+1,j=l;i<=k;i++,j++) a[j]=b[u][i];
                for(int i=l,j=l-1+k-r+1;i<=r;i++,j++) a[j]=b[u][i];

                if(dfs(u+1,depth)) return true;

                memcpy(a,b[u],sizeof(b[u]));//恢复现场
            }
        }
    }
    return false;
}

int main()
{
    cin >> T;
    while(T--)
    {
        cin >> n;
        for(int i=1;i<=n;i++) cin >> a[i];
        int depth=0;//应该从0开始，最多允许操作0次！！！
        while(depth<5 && !dfs(1,depth)) depth++;//迭代加深

        if(depth>=5) cout << "5 or more" <<'\n';
        else cout << depth << '\n';
    }

    return 0;
}