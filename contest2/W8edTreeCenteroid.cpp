#include<string.h>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
typedef pair<double,ll>pdl;
#define debug(x) cerr<<"# "<<x<<endl
const ll N=20005;
const ll base=137;
const ll mod=2147483647;
const int INF = 1<<30;
struct Edge
{
    ll to;
    ll nex;
}tree[N];
ll head[N],cnt,w[N],n,size[N];
ll ans=INF,f[N];
inline void add(ll u,ll v)//链式前向星建树
{
    tree[++cnt].to=v;
    tree[cnt].nex=head[u];
    head[u]=cnt;
}
inline void init()//初始化
{
    memset(head,-1,sizeof head);
    cnt=0;
}
inline void dfs(ll u,ll fa,ll dep)//以u为根，father为fa，深度为dep
{
    size[u]=w[u];//size[u]表示以u为根的子树的大小(结点数，此题每个点要乘以权值，正常情况下应该是1)
    for(int i=head[u];~i;i=tree[i].nex)//遍历所有相连的子树
    {
        if(tree[i].to!=fa)
        {
            dfs(tree[i].to,u,dep+1);//往下走
            size[u]+=size[tree[i].to];
        }
    }
    f[1]+=w[u]*dep;//f[u]表示以u为根的总距离，先预处理求得以1为根，f[1]的值
}
inline void dp(ll u,ll fa)
{
    for(int i=head[u];~i;i=tree[i].nex)
    {
        if(tree[i].to!=fa)//防止自环
        {
            //通过转移方程直接把所有的点当作根的deep算出来然后比较
            f[tree[i].to]=f[u]+size[1]-size[tree[i].to]*2;
            dp(tree[i].to,u);
        }
    }
    ans=min(ans,f[u]);
}
int main()
{
    init();
    scanf("%lld",&n);
    for(int i=1;i<=n;++i)
    {
        ll a,b;
        scanf("%lld",&w[i]);
        scanf("%lld %lld",&a,&b);
        if(a)add(i,a),add(a,i);
        if(b)add(i,b),add(b,i);
    }
    dfs(1,0,0);
    dp(1,0);
    printf("%lld\n",ans);
    return 0;
}

