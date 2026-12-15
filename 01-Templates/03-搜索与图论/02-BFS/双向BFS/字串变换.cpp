// 题目：给定字符串A、B及最多6条替换规则，每次只能替换一个匹配的子串，
// 求将A变为B的最少操作次数，若超过10次或无解，则输出"NO ANSWER!"。
// 例：A=abcd，B=xyz，规则：abc→xu，ud→y，y→yz
// abcd → xud → xy → xyz，共3次。

// 思路：状态空间搜索，每次需要考虑两个维度，1.替换的起点（从字符串哪个位置运用规则）2.运用哪个规则
// 这样下来搜索空间会非常大，故用双向bfs
const int N =10;
string A,B;//起点，终点
int n;
string a[N],b[N];//规则：a[i] -> b[i]

int extend(queue<string> &q,unordered_map<string,int> &da,unordered_map<string,int> &db,string a[],string b[])
{
    //也可以这样写：
    //int d=da[q.front()];
    //while(q.size() && da[q.front()]==d)
    //揭示了 BFS 中「层」的本质：距离搜索起点相同的所有状态的集合  
    int len=q.size();
    while(len--)//每次只扩展一整层！！！循环里会不断有新的进入队列
    {
        auto t=q.front();
        q.pop();

        for(int i=0;i<t.size();i++)//先枚举起点
        {
            for(int j=0;j<n;j++)//再枚举规则
            {
                if(t.substr(i,a[j].size())!=a[j]) continue;
                string s=t.substr(0,i)+b[j]+t.substr(i+a[j].size());
                if(da.count(s)) continue;

                da[s]=da[t]+1;
                q.push(s);

                if(db.count(s)!=0) return da[s]+db[s];
            }
        }
    } 
    return 11;//这轮还没遇到
}

unordered_map<string,int> da,db;//d+vis
int bfs()
{
    if(A==B) return 0;//特判！！！因为双向 BFS 只在扩展出新状态时，才判断两个搜索方向是否相遇

    queue<string> qa,qb;

    qa.push(A),da[A]=0;
    qb.push(B),db[B]=0;

    int step=0;//最多走10步
    while(qa.size() && qb.size())//如果其中有一个搜完了，说明A和B不连通
    {
        int t;
        //小细节：优先搜队列小的，这样效果可能更好
        if(qa.size()<=qb.size()) t=extend(qa,da,db,a,b);
        else t=extend(qb,db,da,b,a);//交换搜索方向时，队列、距离数组、替换规则都要换！！！

        if(t<=10) return t;//合法
        
        if(++step==10) return -1;//超过10步
        //step到10就return，不能是11，不要小看多搜索这一层。BFS的状态数量可能随搜索深度指数级增长，多扩展一层就可能导致超时
    }
    return 0x3f3f3f3f;//不连通
}

int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> A >> B;
    while(cin >> a[n] >> b[n]) n++;

    int t=bfs();
    if(t==-1 || t==0x3f3f3f3f) cout << "NO ANSWER!";
    else cout << t;
    
    return 0;
}