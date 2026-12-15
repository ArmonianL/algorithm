// 题目：给定整数n，构造一个从1开始、以n结尾的严格递增序列，
// 要求除首项外，每一项均为前面任意两项（可为同一项）之和，输出任意一个最短序列。

//特点：搜索深度很深，但是答案很浅（比如答案可能在顶部右边分支的很浅的位置，普通dfs会把左侧所有的情况都搜完）

//每次限制搜索深度，然后从头开始正常dfs，没找到深度+1，然后继续从头开始搜
//每次加深完都从头开始搜，因为前n层节点数之和都没有第n+1层的多，所以重复搜索问题不大

//普通dfs：从头搜到最深，然后从左到右
//迭代加深：从头搜到限制深度，然后从左到右，深度+1，重复上述操作

//迭代加深的本质：牺牲浅层节点的重复搜索，避免进入大量不必要的深层节点

//剪枝与优化：
//1.每次从大到小搜，因为这样能更快到达n（优化搜索顺序）
//2.枚举前面的两个数的时候，如果他们的和之前枚举过就跳过，因为不管选择1和4还是2和3，填入下一个位置的数都相同（排除等效冗余）
//3.可行性剪枝
const int N =104;
int n;
int path[N];

bool dfs(int u,int depth)//(接下来处理第u个位置,限制深度)
{
    if(u==depth+1) return path[u-1]==n;//限制+终点

    bool vis[N]={0};//vis是为了排除当前决策中的等效冗余，而不是整个搜索过程中的冗余，所以不能是全局数组！！！
    for(int i=u-1;i>=1;i--)//1
    {
        for(int j=i;j>=1;j--)
        {
            int s=path[i]+path[j];
            if(s>n) continue;//3，这个放在2前面
            if(vis[s]) continue;//2
            
            if(s<=path[u-1]) continue;//3

            vis[s]=true;
            path[u]=s;
            if(dfs(u+1,depth)) return true;
        }
    }
    return false;
}

int main()
{
    while(cin >> n,n)
    {
        
        path[1]=1;
        int depth=1;
        while(!dfs(2,depth)) depth++;
        for(int i=1;i<=depth;i++) cout << path[i] << ' ';//n不是长度啊，depth才是
        cout << '\n';
    }

    return 0;
}