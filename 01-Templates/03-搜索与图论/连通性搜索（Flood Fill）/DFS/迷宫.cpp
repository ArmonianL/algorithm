// 题目：给定n×n的迷宫（'.'可通行，'#'不可通行），每次只能向上下左右移动一格，
// 判断能否从起点A到达终点B（A、B可能重合），若能输出"YES"，否则输出"NO"。

//不恢复现场是在搜索所有可达的点，恢复现场是在搜索所有可能的路径，本题不需要恢复
const int N =105;
int t,n,xa,xb,ya,yb;
char g[N][N];

bool vis[N][N];
int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};

bool dfs(int x,int y)
{
    if(g[x][y]=='#') return false;//特判
    if(x==xb && y==yb) return true;

    vis[x][y]=true;
    for(int i=0;i<4;i++)
    {
        int a=x+dx[i],b=y+dy[i];
        if(a<1 || a>n || b<1 || b>n) continue;
        if(vis[a][b]) continue;
        if(g[a][b]=='#') continue;

        if(dfs(a,b)) return true;
    }
    return false;
}

int main()
{
    cin >> t;
    while(t--)
    {
        memset(vis,false,sizeof(vis));
        cin >> n;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                cin >> g[i][j];

        cin >> xa >> ya >> xb >> yb;
        xa++,ya++,xb++,yb++;

        if(dfs(xa,ya)) cout << "YES\n";
        else cout << "NO\n";
    }

    return 0;
}