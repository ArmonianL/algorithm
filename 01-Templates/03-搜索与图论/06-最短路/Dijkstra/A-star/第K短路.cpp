//第K短路A*与普通堆优化Dijkstra的区别：
//① 堆排序依据：g -> g+h。
//   本题通过反向建图+一次Dijkstra，求出估价函数h。
//② 取消实际距离数组，将每条路径的实际距离g存入堆中。
//   因为同一个节点可能对应多条不同长度的路径。
//   堆中存储：{g+h,{g,节点编号}}。
//③ 取消距离松弛限制，即使距离没有变小也可以入堆。
//   因为当前较长的路径可能构成后面的第K短路。
//④ 将vis永久判重改为cnt次数剪枝，每个节点最多扩展K次。
//   因为第K+1短路及之后的路径，可以被前K条路径替代。
//⑤ 终点第一次出队时结束 -> 终点第K次出队时结束。
//⑥ 若起点等于终点，则k++，排除长度为0的空路径（本题要求至少经过一条边）。

//第K短路当然可以使用Dijkstra求解，A*只是在其基础上加入启发式函数，减少无效搜索。

//本题选择真实最短距离作为估价函数的原因：
//① 真实最短距离是不高估条件下最准确的估价。
//② 通过反向建图+一次Dijkstra，可以低成本地预处理所有估价值。
//③ 本题求第K短路，求出第一短路并没有解决原问题。

//其他题目不能无脑选择真实最短距离作为估价函数，
//因为计算真实最短距离的开销可能不亚于直接解决原问题，失去A*优化的意义。
//估价函数设计的本质：在保证不高估的前提下，用尽可能小的计算开销，换取尽可能大的搜索空间缩减。
using PII=pair<int,int>;
using PIII=pair<int,PII>;
const int N =20010;
int n,m,st,ed,k;
int h[N],rh[N],e[N],w[N],ne[N],idx;//邻接表反向建图

void add(int h[],int a,int b,int c)//多一个参数
{
    e[idx]=b,w[idx]=c,ne[idx]=h[a],h[a]=idx++;
}

int d[N];
int vis[N];
void dijkstra()//从终点跑一遍djkstra求最短路当作本题的估价函数
{
    priority_queue<PII,vector<PII>,greater<PII>> pq;//{d,ver}
    memset(d,0x3f,sizeof(d));

    d[ed]=0;
    pq.push({0,ed});

    while(pq.size())
    {
        auto t=pq.top();
        pq.pop();

        int ver=t.second;
        int distance=t.first;
        if(vis[ver]) continue;
        vis[ver]=true;

        for(int i=rh[ver];i!=-1;i=ne[i])
        {
            int j=e[i];
            if(distance+w[i]<d[j])
            {
                d[j]=distance+w[i];
                pq.push({d[j],j});
            }
        }
    }
}

int astar()
{
    //第K短路需要保留到达同一节点的多条不同路径，
    //一个d[ver]无法记录各条路径的实际距离g，
    //因此取消实际距离数组d，直接在优先队列中存储{g+h,{g,节点编号}}。
    priority_queue<PIII,vector<PIII>,greater<PIII>> pq;

    pq.push({d[st],{0,st}});

    int cnt[N]={0};
    while(pq.size())
    {
        auto t=pq.top();
        pq.pop();

        int ver=t.second.second;
        int distance=t.second.first;
        //取消vis，可以重复扩展，不关心中间的情况

        cnt[ver]++;
        if(ver==ed)
        {
            if(cnt[ver]==k) return distance;
        }
        else 
        {
            if(cnt[ver]==k+1) continue;//剪枝
        }
        //本质上，这个剪枝和普通 Dijkstra 的 vis 优化是对应的
        //普通最短路：每个节点只需扩展1次，使用vis剪枝。
        //第K短路：每个节点最多扩展K次，使用cnt剪枝。
        //不剪枝时，同一个节点可能被大量重复扩展，导致路径数量爆炸，甚至无法结束搜索。

        for(int i=h[ver];i!=-1;i=ne[i])
        {
            int j=e[i];
            //即使距离没有变小也要入堆，因为当前较长的路径可能构成后面的第K短路
            pq.push({distance+w[i]+d[j],{distance+w[i],j}});
        }
    }
    return -1;
}

int main()
{
    cin >> n >> m;
    memset(h,-1,sizeof(h));
    memset(rh,-1,sizeof(rh));

    for(int i=1;i<=m;i++)
    {
        int a,b,c;cin >> a >> b >> c;
        add(h,a,b,c);
        add(rh,b,a,c);
    }    
    cin >> st >> ed >> k;
    if(st==ed) k++;//因为本题要求路径至少包含一条边，而当起点等于终点时，第一次出队对应的是长度为 0 的空路径，需要排除

    dijkstra();
    cout << astar();

    return 0;
}