// 题目：给定H×W的网格（'.'为黑砖，'#'为红砖，'@'为起点），
// 只能向上下左右相邻的黑砖移动，求从起点出发能到达的黑砖数量（包含起点）。
const int N =24;
int n,m;
char g[N][N];

int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
bool vis[N][N];
int dfs(int x,int y)
{
    int cnt=1;
    vis[x][y]=true;

    for(int i=0;i<4;i++)
    {
        int a=x+dx[i],b=y+dy[i];
        if(a<1 || a>n || b<1 || b>m) continue;
        if(vis[a][b]) continue;
        if(g[a][b]=='#') continue;

        cnt+=dfs(a,b);
    }
    return cnt;
}

int main()
{
    while(cin >> m >> n,n || m)
    {
        memset(vis,false,sizeof(vis));
        int x,y;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=m;j++)
            {
                cin >> g[i][j];
                if(g[i][j]=='@') 
                {
                    x=i;
                    y=j;
                }
            }
            
        cout << dfs(x,y) << '\n';
    }    

    return 0;
}