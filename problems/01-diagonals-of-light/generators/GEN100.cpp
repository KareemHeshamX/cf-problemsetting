#include <bits/stdc++.h>
#include "testlib.h"
using namespace std;
#define enl '\n'
#define ll long long

int main(int argc, char* argv[])
{
    
    registerGen(argc, argv, 1);
    int MaxN=1e2;
    int MaxM=1e2;
    int MaxN_M=1e6;
    int MaxT=1e3;
    ll sum=0;
    vector<vector<vector<char> > > TestCases;
    vector<pair<int,int> > TestCases_N_M;
    while(MaxT--)
    {
        int n=rnd.next(1, MaxN);
        int m=rnd.next(1, MaxM);
        sum+=n*m;
        if(sum>MaxN_M)
            break;

        vector<vector<char> > Each(n,vector<char>(m));
        string av="01";
        for(int i=0;i<n;i++)
            for(int j=0;j<m;j++)
            {
                Each[i][j]=av[rnd.next(0,1)];
            }

        TestCases.push_back(Each);
        TestCases_N_M.push_back({n,m});
    }


    cout<<TestCases.size()<<enl;
    for(int i=0;i<TestCases.size();i++)
    {
        cout<<TestCases_N_M[i].first<<" "<<TestCases_N_M[i].second<<enl;
        for(auto j:TestCases[i])
        {
            for(auto k:j)
                cout<<k;

            cout<<enl;
        }
    }
}
