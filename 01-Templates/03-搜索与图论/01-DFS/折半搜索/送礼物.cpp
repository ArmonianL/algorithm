// 题目：给定N个礼物的重量，从中任选若干个，使总重量不超过W，求能选出的最大总重量。

//折半搜索

//剪枝与优化：
//1.从大到小搜索（优化搜索顺序）
//2.可行性剪枝
const int N =50;
int n,m;
int ans;
int k;
int w[N];
int weights[(1 << 25)+1];//保存左边一组中的所有可能的重量

int cnt;
void dfs1(int u,int s)//(下面考虑第u个,当前的重量之和为s)
{
    if(u==k+1)//终点
    {
        weights[++cnt]=s;
        return;
    }
    //选
    if((ll)s+w[u]<=m) dfs1(u+1,s+w[u]);//2
    //不选
    dfs1(u+1,s);
}

void dfs2(int u,int s)
{
    if(u==n+1)
    {
        //二分找第一组里面使得weights[i]+s<=m的最大weights[i]
        int l=1,r=cnt;
        while(l<r)
        {
            int mid=(l+r+1)/2;
            if((ll)weights[mid]+s<=m) l=mid;
            else r=mid-1;
        }
        ans=max(ans,weights[l]+s);
        return;
    }
    //选
    if((ll)s+w[u]<=m) dfs2(u+1,s+w[u]);
    //不选
    dfs2(u+1,s);
}

int main()
{
    cin >> m >> n;
    for(int i=1;i<=n;i++) cin >> w[i];

    //1
    sort(w+1,w+1+n);
    reverse(w+1,w+1+n);

    //这个中间值可以自己选择，让最后的总时间复杂度尽可能小
    k=n/2;

    dfs1(1,0);

    //对第一组排序去重
    sort(weights+1,weights+1+cnt);
    cnt=unique(weights+1,weights+1+cnt)-(weights+1);

    dfs2(k+1,0);

    cout << ans;

    return 0;
}