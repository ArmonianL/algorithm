// 题目：制作一个M层圆柱形生日蛋糕，总体积为Nπ，要求每层的半径和高度均严格大于上一层，
// 求除最底层底面外，蛋糕外表面积的最小值Sπ。

// 生日蛋糕：搜索优化与剪枝
// u：剩余层数，v：已用体积，s：已累积表面积。

// ① 搜索顺序优化：自底向上搜索，R、H均从大到小枚举。

// ② 限制枚举范围（可行性剪枝）：
//    剩余u层，半径和高度严格递减，因此 R[u],H[u]>=u，且均小于下一层。
//    又因为 R[u]^2*H[u]<=N-v，且 H[u]>=u，得到 R[u]<=sqrt((N-v)/u)。
//    因此：
//    u<=R[u]<=min(R[u+1]-1,sqrt((N-v)/u)) 因为先枚举r再枚举h所以H[u]不知道
//    u<=H[u]<=min(H[u+1]-1,(N-v)/R[u]^2)  这里的R[u]是知道的

// ③ 利用剩余层数构造最小体积、表面积（最优性剪枝）：
//    剩余u层的半径、高度最小分别为u,u-1,...,1。
//    minV[u]=Σ(i^3), i=1...u
//    minS[u]=Σ(2*i^2), i=1...u
//    若 v+minV[u]>N，剩余体积不够，剪枝。
//    若 s+minS[u]>=ans，即使采用最小表面积也无法更优，剪枝。

// ④ 利用剩余体积估计剩余表面积（最优性剪枝）：
//    N-v=Σ(R[k]^2*H[k])
//    S_rem=Σ(2*R[k]*H[k])
//    因为 R[k]<R[u+1]，所以：
//    S_rem=Σ(2*R[k]^2*H[k]/R[k])
//          >2*(N-v)/R[u+1]
//    又因为表面积为整数，所以剩余表面积至少为：
//    floor(2*(N-v)/R[u+1])+1
//    若 s+floor(2*(N-v)/R[u+1])+1>=ans，剪枝。
const int N =24;
const int INF=0x3f3f3f3f;
int n,m;//总体积，层数
int minv[N],mins[N];
int R[N],H[N];
int ans=INF;

void dfs(int u,int v,int s)//还剩下u层（也就是接下来处理第u层），已有体积，已有表面积
{
    if(v+minv[u]>n) return;//3
    if(s+mins[u]>=ans) return;//3
    
    //终点
    if(u==0)
    {
        if(v==n) ans=s;
        return;
    }//因为剪枝4一定要求要有剩余层，所以终点判断要放在剪枝4之前
    
    if(s+floor(2*(n-v)/R[u+1])+1>=ans) return;//4

    for(int r=min(R[u+1]-1,(int)sqrt((n-v)/u));r>=u;r--)//1 2
    {
        for(int h=min(H[u+1]-1,(n-v)/r/r);h>=u;h--)
        {
            R[u]=r;
            H[u]=h;

            int t=(u==m?r*r:0);

            dfs(u-1,v+r*r*h,s+2*r*h+t);
        }
    }
}

int main()
{
    cin >> n >> m;

    R[m+1]=H[m+1]=INF;//哨兵，不要漏掉！！！
    
    for(int i=1;i<=m;i++)
    {
        minv[i]=minv[i-1]+i*i*i;
        mins[i]=mins[i-1]+2*i*i;
    }
    
    dfs(m,0,0);

    cout << (ans==INF?0:ans);//无解输出0

    return 0;
}