//八数码问题有解 <=> 逆序对数量是偶数
//证明：如果x左右横向移动，不改变逆序对数量，如果纵向移动就是把某个数移动到2个数之前或之后，逆序对改变偶数个

// 横向移动（跨过0个数）       纵向移动（跨过2个数）
// 1 2 3      1 2 3           1 2 3      1 2 3
// 4 x 5  ->  4 5 x           4 x 5  ->  4 7 5
// 6 7 8      6 7 8           6 7 8      6 x 8
// 12345678 → 12345678        12345678 → 12347568
// 逆序对：0 → 0              逆序对：0 → 2
string st,ed;

int f(string s)//估价函数：所有数字到各自目标位置的曼哈顿距离之和（不包括空格 x）
{
    int res=0;
    for(int i=0;i<9;i++)
    {
        if(s[i]=='x') continue;
        int x=i/3,y=i%3;
        int edx=(s[i]-'0'-1)/3,edy=(s[i]-'0'-1)%3;//s[i]是字符，还需要再-1！！！
        res+=(abs(x-edx)+abs(y-edy));
    }
    return res;
}

unordered_map<string,int> d;
unordered_map<string,pair<char,string>> pre;
string dijkstra(string st)//不要当成bfs写了，虽然本题是bfs，但是A*本质是dijkstra，也就是说vis的时机应该是出队
{
    priority_queue<pair<int,string>,vector<pair<int,string>>,greater<pair<int,string>>> pq;//小根堆
    int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
    char op[4]={'u','d','l','r'};
    
    d[st]=0;
    pq.push({d[st]+f(st),st});//不要漏掉d

    while(pq.size())
    {
        auto t=pq.top();
        pq.pop();

        string s=t.second; 

        //因为A* 中间节点第一次出队时，不一定能确定最短距离
        //所以堆优化的dijkstra算法的用vis来continue的代码要删掉：
        //if(vis[ver]) continue;
        //vis[ver]=true;

        /*
            这里补充一个可有可无的小优化：
            if(t.first!=d[s]+f(s)) continue;
            若入堆时的g+h与当前最新的g+h不相等，说明该堆元素已过期，直接跳过，避免无效的重复扩展。
        */

        if(s==ed)
        {
            string ans;

            string end=ed;
            while(end!=st)//建议这样写，不然如果起点就是终点可能死循环
            {
                ans+=pre[end].first;
                end=pre[end].second;
            }

            reverse(ans.begin(),ans.end());
            return ans;
        }

        int xx;//找x的位置
        for(int i=0;i<s.size();i++)
        {
            if(s[i]=='x') xx=i;
        }
        
        string inits=s;
        for(int i=0;i<4;i++)
        {
            int x=xx/3+dx[i],y=xx%3+dy[i];
            if(x<0 || x>=3 || y<0 || y>=3) continue;

            s=inits;
            swap(s[x*3+y],s[xx]);

            //数组d会提前初始化为INF，所以不要加一个判断，但是这里的d是哈希表：不存在的状态相当于距离为INF
            if(!d.count(s) || d[inits]+1<d[s])
            {
                d[s]=d[inits]+1;
                pre[s]={op[i],inits};
                pq.push({d[s]+f(s),s});
            }
        }
    }
    return "noanswer";
}

int main()
{
    vector<int> if_unsolvable;
    for(int i=0;i<9;i++)
    {
        char c;cin >> c;
        st+=c;
        if(c!='x') if_unsolvable.push_back(c-'0');
    }
    ed="12345678x";

    int cnt=0;
    for(int i=0;i<8;i++)
    {
        for(int j=i+1;j<8;j++)
        {
            if(if_unsolvable[i]>if_unsolvable[j]) cnt++;
        }
    }

    if(cnt%2==1) cout << "unsolvable";
    else cout << dijkstra(st);
    
    return 0;
}