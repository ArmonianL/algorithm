// 题目：给定n个单词和指定的开头字母，每个单词最多使用两次，
// 相邻单词通过前一个的后缀与后一个的前缀重合连接，重合长度至少为1且小于两个单词的长度，
// 求以指定字母开头的最长接龙长度。
// 例：beast + astonish → beastonish（重合部分为ast）。
const int N =24;
int n;
int ans;
string word[N];
char st;

int g[N][N];//g[i][j]表示第i个第j个单词之间能重合的数量

int used[N];//每个单词最多用两遍
void dfs(string dargon,int last)//(连接后的龙，最后一个连接上去的单词编号)，这里dfs理解为执行连接并拓展
{
    //执行连接
    used[last]++;
    //更新答案
    ans=max(ans,(int)dargon.size());
    //拓展
    for(int i=1;i<=n;i++)
    {
        if(g[last][i] && used[i]<2) dfs(dargon+word[i].substr(g[last][i]),i); 
    }
    //恢复现场
    used[last]--;
}

int main()
{
    cin >> n;
    for(int i=1;i<=n;i++) cin >> word[i];   
    cin >> st;

    //预处理单词之间的能否连接
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++) 
        {
            for(int k=1;k<min(word[i].size(),word[j].size());k++)//因为最后要求最大的长度，所以这里可以贪心选择重合的长度尽可能的小
            {
                if(word[i].substr(word[i].size()-k,k)==word[j].substr(0,k))
                {
                    g[i][j]=k;
                    break;
                }
            }
        }
    }

    for(int i=1;i<=n;i++)
    {
        if(word[i][0]==st) dfs(word[i],i);
    }

    cout << ans;

    return 0;
}