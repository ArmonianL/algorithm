// 题目：给定n×m的棋盘及马的初始位置(x,y)，马只能按日字形移动，
// 求不重复经过任何点且遍历整个棋盘的路径总数。
const int N =10;
int t,n,m,x,y;
int ans;

int dx[8]={-2,-2,-1,1,2,2,1,-1};
int dy[8]={-1,1,2,2,1,-1,-2,-2};
bool vis[N][N];
void dfs(int x,int y,int cnt)
{
    if(cnt==n*m) ans++;

    vis[x][y]=true;

    for(int i=0;i<8;i++)
    {
        int a=x+dx[i],b=y+dy[i];
        if(a<1 || a>n || b<1 || b>m) continue;
        if(vis[a][b]) continue;
        dfs(a,b,cnt+1);//这里千万不能++cnt，因为会修改当前dfs的cnt导致后面的兄弟分支错误！！！
    }

    vis[x][y]=false;
}

int main()
{
    cin >> t;
    while(t--)
    {
        //因为有恢复现场，所以每组数据不需要memset(vis,false,sizeof(vis))
        ans=0;
        cin >> n >> m >> x >> y;
        x++,y++;
        dfs(x,y,1);
        cout << ans << '\n';
    }

    return 0;
}