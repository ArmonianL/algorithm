// 题目：给定N只猫的重量和缆车最大载重W，每辆缆车可搭载多只猫且总重量不超过W，
// 求运送所有猫所需的最少缆车数。

//思路：以猫为中心，每轮dfs给一只猫分组（按照数组正向顺序）
const int N =20;
int n,m;
int ans;
int w[N];
int sum[N];//第i组目前的重量

void dfs(int u,int k)//考虑第u只猫，当前已经有k组
{
if(k>=ans) return;//最优性剪枝
if(u==n+1)//终点
{
    ans=k;
    return;
}

//第u只猫分到已有组（没说一定能分，如果能分就会dfs。不能分这段代码写了也没问题）
for(int i=1;i<=k;i++)
{
    if(sum[i]+w[u]<=m)//可行性剪枝，说白了就是满足题目要求
    {
        sum[i]+=w[u];
        dfs(u+1,k);
        sum[i]-=w[u];//恢复现场
    }
}

//第u只猫分到新开的组
sum[k+1]=w[u];
dfs(u+1,k+1);
sum[k+1]=0;//恢复现场
}

int main()
{
cin >> n >> m;
for(int i=1;i<=n;i++) cin >> w[i];
ans=n;//别忘记！！！

//优化搜索顺序：既然按照数组顺序搜索，我尽量先搜比较重的猫，因为这样的分支会少（后面的猫可以选择的组变少）
sort(w+1,w+1+n);
reverse(w+1,w+1+n);

dfs(1,0);//一开始没有组

cout << ans;

return 0;
}