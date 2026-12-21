#include<bits/stdc++.h>
#define ll unsigned long long
using namespace std;
#define endl '\n'
#define all(x) x.begin(),x.end()
#define sz(x) int(x.size())
const int N=1500,K=1e4+5,mod=1e9+7;
int dp[N][K];

int fun(int idx,int rem)
{
    if(rem<0)return 0;
    if(idx==0)return rem==0;
    int &ret=dp[idx][rem];
    if(~ret)return ret;
    ret=fun(idx-1,rem);
    ret+=fun(idx-1,rem-1);
    ret%=mod;
    ret+=fun(idx-1,rem-2);
    ret%=mod;
    return ret;
}
void solve()
{
    int n,k;
    cin>>n>>k;
    if(n*7>k)
    {
        cout<<0<<endl;
        return;
    }
    k-=n*7;
    cout<<fun(n,k)<<endl;
}
int main()
{
    cin.tie(0)->sync_with_stdio(false);
    int t = 1;
    memset(dp,-1,sizeof dp);
    cin >> t;
    while (t--)
        solve();
}