// 题目：给定R×C的网格，每个格子有一条可旋转的对角线（'/'或'\'），
// 只能沿对角线移动，求使左上角与右下角连通的最少旋转次数。
// 图例：
// +---+---+---+---+---+
// | \ | \ | / | \ | \ |
// +---+---+---+---+---+
// | \ | \ | / | / | / |
// +---+---+---+---+---+
// | / | \ | \ | \ | \ |
// +---+---+---+---+---+
// '+'表示接点，水平和竖直方向不可通行。

//思路：可以抽象成边权为1和0的最短路问题
//+表示每个节点，/和\表示边，如果能直接走边权就是0，否则边权就是1（代价为1）

//本题性质：每次斜向移动，x和y同时变化±1，故x+y的奇偶性不变，(R+C)%2==1时无解。
// 同一格子的两条对角线分别连接奇数点和偶数点，路径只能经过其中一条，不会产生旋转冲突。
const int N =505;
int t,n,m;
char g[N][N];

int d[N][N];
bool vis[N][N];//bfs每个点只更新一次（因为边权相同），但是0-1bfs相当于是dijkstra，一个点可能被更新多次，所以需要vis
int bfs()
{
    memset(vis,false,sizeof(vis));
    memset(d,0x3f,sizeof(d));//和dijkstra一样，不能是-1

    deque<PII> q;
    int dx[4]={-1,-1,1,1},dy[4]={-1,1,1,-1};//顺时针四个方向的点
    int ix[4]={-1,-1,0,0},iy[4]={-1,0,0,-1};
    /*
        +---+---+
        | \ | \ |
        +---+---+ 两个坐标系，点坐标系，边坐标系，对于中间的点(2,2)，
        | \ | \ | 其顺时针四条边的坐标依次为(1,1)(1,2)(2,2)(2,1)，由此算出偏移量ix，iy
        +---+---+
    */
    char choice[5]="\\/\\/";// \\是转义字符

    d[1][1]=0;
    q.push_back({1,1});

    while(q.size())
    {
        auto t=q.front();
        q.pop_front();

        if(vis[t.first][t.second]) continue;
        vis[t.first][t.second]=true;

        if(t.first==n+1 && t.second==m+1) return d[n+1][m+1];

        for(int i=0;i<4;i++)//四个方向的选择
        {
            int x=t.first+dx[i],y=t.second+dy[i];
            int ex=t.first+ix[i],ey=t.second+iy[i];//边的坐标

            if(x<1 || x>n+1 || y<1 || y>m+1) continue;///终点是(n+1,m+1)！！！！
            int w=(g[ex][ey]!=choice[i]);
            if(vis[x][y]) continue;
            if(d[t.first][t.second]+w>=d[x][y]) continue;//没有更新
            
            d[x][y]=d[t.first][t.second]+w;
            if(w) q.push_back({x,y});
            else q.push_front({x,y});
        }
    }
    return -1;
}

int main()
{
    cin >> t;
    while(t--)
    {
        cin >> n >> m;

        for(int i=1;i<=n;i++)
            for(int j=1;j<=m;j++)
                cin >> g[i][j];
        if((n+1+m+1)%2==0) cout << bfs() << '\n';
        else cout << "NO SOLUTION" << '\n';
    }

    return 0;
}