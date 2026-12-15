// 题目：给定一个9×9的数独（'.'表示空格），填入数字1~9，
// 使每行、每列及每个3×3九宫格内的数字1~9均恰好出现一次，输出完整数独。

//思路：
// 1.策略：每次选择一个空格子填数
// 2.终点：填完所有数
// 3.剪枝和优化：
// 搜索顺序优化：每次选择可填数个数最小的格子
// 可行性剪枝：行、列、九宫格满足规则（1-9）：我们可以进行状态压缩，用一个二进制数，第k位为1表示可以填，然后三者&一下，1表示能填的数
// 4.状态：当前还有多少个数没有填
char g[10][10];
string s;
int row[10],col[10],nine[3][3];//行，列，九宫格（一共3x3个九宫格，这里九宫格是从(0,0)开始的）
int map[1 << 12];//lowbit返回的是十进制数2的幂次方，这里map[2^k]=k
int ones[1 << 12];//十进制数里面有多少个1

int lowbit(int x)
{
    return x & -x;
}

int get(int x,int y)//压缩完的十进制数
{
    return row[x] & col[y] & nine[(x-1)/3][(y-1)/3];
}

void draw(int x,int y,int t,bool is_set)//(x,y,要填的数,是要填还是清除)
{
    if(is_set)
    {
        g[x][y]=t+'0';
        row[x]-=(1 << (t-1));
        col[y]-=(1 << (t-1));
        nine[(x-1)/3][(y-1)/3]-=(1 << (t-1));
    }
    else
    {
        g[x][y]='.';
        row[x]+=(1 << (t-1));
        col[y]+=(1 << (t-1));
        nine[(x-1)/3][(y-1)/3]+=(1 << (t-1));
    }
}

bool dfs(int cnt)
{
    if(cnt==0) return true;//终点

    int minx=-1,miny=-1;//找可填数个数最小的空格
    int num;//压缩完的十进制数
    for(int i=1;i<=9;i++)
    {
        for(int j=1;j<=9;j++)
        {
            int t=get(i,j);
            if(g[i][j]=='.' && (minx==-1 || ones[t]<ones[num]))
            {
                minx=i;
                miny=j;
                num=t;
            }
        }
    }

    for(int i=num;i;i-=lowbit(i))
    {
        int k=::map[lowbit(i)]+1;
        draw(minx,miny,k,true);
        if(dfs(cnt-1)) return true;//这一行不能只有：dfs(cnt-1);
        draw(minx,miny,k,false);
    }

    return false;
}

int main()
{
    for(int i=0;i<11;i++)   ::map[1 << i]=i;
    for(int i=0;i<1 << 12;i++)
        for(int j=0;j<12;j++)
            ones[i]+=(i >> j & 1);

    while(cin >> s,s[0]!='e')
    {
        for(int i=1;i<=9;i++)
            row[i]=col[i]=(1 << 9)-1;

        for(int i=0;i<3;i++)
            for(int j=0;j<3;j++)
                nine[i][j]=(1 << 9)-1;

        //初始化图
        for(int i=1,k=0;i<=9;i++)
            for(int j=1;j<=9;j++)
            {
                if(s[k]=='.')
                {
                    g[i][j]='.';
                }
                else 
                {
                    draw(i,j,s[k]-'0',true);
                }
                k++;
            }

        int cnt=0;
        for(int i=1;i<=9;i++)
            for(int j=1;j<=9;j++)
                if(g[i][j]=='.')
                {
                    cnt++;
                }

        if(dfs(cnt)) 
        {
            for(int i=1;i<=9;i++) 
            for(int j=1;j<=9;j++) cout << g[i][j];
            cout << '\n';
        }
    }

    return 0;
}