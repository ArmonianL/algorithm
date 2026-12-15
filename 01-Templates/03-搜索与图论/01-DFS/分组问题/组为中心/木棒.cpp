// 题目：给定若干长度不超过50的木棒碎片，将它们拼接成若干根长度相等的原始木棒，
// 求原始木棒的最小可能长度。

//思路：先从小到大枚举木棒长度
//决策：这里的组数已经确定了，但是我们还是一组一组放木棍
//终点：木棍放满
//剪枝优化：
// 1.木棒长度只能是总长度的因数（可行性剪枝）
// 2.搜索顺序：长度从大到小（优化搜索顺序）
// 3.还是按照木棍下标从小到大的顺序考虑（排除等效冗余）
// 4.添加木棍后长度不能超过木棒（可行性剪枝）
// 5.如果某个长度的木棍不可行，那么后面和它相同长度的木棍都不可行（可行性剪枝）：
// 假如1和2长度相同，1放在第i根木棒a位置不可行，2放在a位置可行，1只能放在a位置后面比如第i+1根木棒的b位置。
// 那么在该可行方案下，交换1和2的位置，那么得到的方案显然也是可行的，那么就与原来条件矛盾
// 6.如果某个木棍放在开头不可行，那么这个方案就不可行（可行性剪枝）：
// 因为如果这个木棍放后面某个位置可行的话，我在那个位置所在木棒中随意交换木棍位置，让这个木棍变成开头。这样这个木棍放开头的方案就可行了，矛盾
// 7.如果某个木棍放在结尾不可行，那么这个方案就不可行（可行性剪枝）：
// 同6
//状态：见dfs
const int N =70;
int n,w[N],sum,length;

bool vis[N];
bool dfs(int k,int s,int st)//(已经拼好的木棒数,当前在拼的木棒的已有长度,后面添加的木棍下标>=st)：返回方案可不可行  //3
{
    if(k*length==sum) return true;//终点
    //考虑下一根木棒
    if(s==length) return dfs(k+1,0,1);//这种情况别漏掉！！！

    //考虑当前木棒
    for(int i=st;i<=n;i++)
    {
        if(vis[i]) continue;
        if(s+w[i]>length) continue;//4

        vis[i]=true;
        if(dfs(k,s+w[i],i+1)) return true;
        vis[i]=false;
        //5
        int j=i;
        while(j<=n && w[j]==w[i]) j++;
        i=j-1;
        //6
        if(s==0) return false;//之前没有return true，说明这个木棍放开头不行，后面也不用再考虑了
        //7
        if(s+w[i]==length) return false;
    }
    return false;
}

int main()
{
    while(cin >> n,n)
    {
        for(int i=1;i<=n;i++) cin >> w[i];

        sum=0;
        memset(vis,false,sizeof(vis));//别忘记！！！

        for(int i=1;i<=n;i++) sum+=w[i];
        //2
        sort(w+1,w+1+n);
        reverse(w+1,w+1+n);

        length=1;
        while(true)
        {
            if(sum%length==0 && dfs(0,0,1))//1
            {
                cout << length << '\n';
                break;
            }
            length++;
        }
    }

    return 0;
}