// 题目：给定n个正整数，将它们分组，使每组内任意两个数互质，求最少分组数。

//思路：因为同一组中不考虑数的顺序，所以我们可以认为规定一个考虑顺序（编号从小到大），这样就不会导致重复情况
//所以我们其实就是对分组情况进行dfs。当选完所有的数代表到达终点
//用哪些参数（维度）描述当前分组状态：当前是第几组，当前组中数的个数，已经选了多少个数，接下来从哪个数开始考虑
const int N =13;
int n;
int a[N];
int group[N][N];
int ans=N;

int gcd(int a,int b)
{
    return b?gcd(b,a%b):a;
}

bool check(int g[N],int x)
{
    for(int i=1;i<=n;i++)
    {
        if(g[i]==0) continue;
        if(gcd(g[i],x)>1) return false;
    }
    return true;
}

bool vis[N];
void dfs(int g,int gc,int ac,int st)
{
    if(g>=ans) return;//最优性剪枝
    
    if(ac==n)
    {
        ans=min(ans,g);
        return;
    }

    int tag=true;
    for(int i=st;i<=n;i++)//这个不强调遍历顺序，只是枚举出接下来可以选择的数（这些数彼此之间地位相等）
    {
        if(!vis[i] && check(group[g],a[i]))
        {
            vis[i]=true;
            group[g][gc+1]=a[i];

            dfs(g,gc+1,ac+1,i+1);

            vis[i]=false;
            group[g][gc+1]=0;

            tag=false;
        }
    }
    if(tag) dfs(g+1,0,ac,1);//说明没法选
}

int main()
{
    cin >> n;
    for(int i=1;i<=n;i++) cin >> a[i];

    dfs(1,0,0,1);

    cout << ans;

    return 0;
}