//O(m log n)
const int N =150010;
int h[N],e[N],w[N],ne[N],idx;

void init()
{
    memset(h,-1,sizeof(h));
}

void add(int a,int b,int c)
{
    e[idx]=b;w[idx]=c;ne[idx]=h[a];h[a]=idx++;
}

bool vis[N];//用于标记节点i的最短距离是否已经确定，若已确定，则再次出堆时直接跳过，避免重复处理。
int dis[N];
int dijkstra()
{
    priority_queue<PII,vector<PII>,greater<PII>> pq;//{最短距离，节点编号}

    memset(dis,0x3f,sizeof(dis));
    dis[1]=0;
    pq.push({0,1});

    while(pq.size())
    {
        auto t=pq.top();
        pq.pop();

        int ver=t.second;//pq.first在代码中用不到,但是是用来形成小根堆的

        //入队时vis！！！！！！！！！！！！
        if(vis[ver]) continue;
        vis[ver]=true;

        for(int i=h[ver];i!=-1;i=ne[i])
        {
            int j=e[i];
            if(dis[ver]+w[i]<dis[j])//只有距离被更新（变小）的点，才需要重新入堆，因为没更新的点如果之前已经入堆，其候选距离还保留在堆中。
            {
                dis[j]=dis[ver]+w[i];
                pq.push({dis[j],j});
            }
        }
    }

    if(dis[n]==0x3f3f3f3f) return -1;
    else return dis[n];
}

int main()
{
    cin >> n >> m;init();
    while(m--)
    {
        int a,b,c;cin >> a >> b >> c;
        add(a,b,c);
    }
    cout << dijkstra();

    return 0;
}