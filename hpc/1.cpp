#include <iostream>
#include <vector>
#include<queue>
#include<omp.h>
using namespace std;

void bfs(int n,int start,vector<vector<int>>adj){
    vector<bool>visited(n,false);
    queue<int>q;
    q.push(start);
    visited[start]=true;
    while (!q.empty())
    {
        int front=q.front();
        cout<<front<<" ";
        q.pop();
        #pragma omp parallel for
        for(int neighbour:adj[front]){
            #pragma omp critical
            if (!visited[neighbour])
            {
                q.push(neighbour);
                visited[neighbour]=true;
            }
            
        }
    }
    
}

void dfs(int n ,int start, vector<vector<int>>adj,vector<bool>vis){
    cout<<start<<" ";
    vis[start]=true;
    #pragma omp parallel for
    for ( int neighbour:adj[start])
    {
        if (!vis[neighbour])
        {
            dfs(n,neighbour,adj,vis);
        }
        
    }
    

}
int main() {
    cout << "Hello, World!" << endl;
    int n=6;
    vector<vector<int>>adj(n);
    
    adj[0] = {1, 2};
    adj[1] = {0, 3, 4};
    adj[2] = {0, 5};
    adj[3] = {1};
    adj[4] = {1};
    adj[5] = {2};
    bfs(n,0,adj);
    cout<<endl;

    vector<bool>vis(n,false);
    dfs(n,0,adj,vis);
    return 0;
}