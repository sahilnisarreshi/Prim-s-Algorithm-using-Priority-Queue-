#include<bits/stdc++.h>
#define pp pair<int,int>
using namespace std;
vector<list<pair<int,int>>> gr;
void add_edge(int u,int v,int wt,bool bi_dir = true){
    gr[u].push_back({v,wt});
    if(bi_dir){
        gr[v].push_back({u,wt});
    }
}
int prims(int src,int n){
    priority_queue<pp,vector<pp>,greater<pp>> pq; // priority queue of pair<int,int>
    unordered_set<int> vis; // for wheather the vertices is visited or not
    vector<int> parent(n+1); // vector of parent 
    unordered_map<int,int> mp; // mapping of edges
    for(int i=1;i<=n;i++){
        mp[i]=INT16_MAX; // SAY large value like infinity
    }
    pq.push({0,src});
    mp[src]=0;
    int total_edges = 0;
    int result =0; // summof weights
    while(total_edges<=n-1 && ! pq.empty()){ // in MST we have n-1 edges
        pp curr = pq.top();
        if(vis.count(curr.second)){ // first is weight and second is vertex
            pq.pop();
            continue; // because already visited
        }
        // if not visited yet
        vis.insert(curr.second);
        total_edges++;
        result+=curr.first;
        pq.pop();
        for(auto neighbour : gr[curr.second]){
            if(! vis.count(neighbour.first) && mp[neighbour.first]>neighbour.second){ // if edge of this edge wt is not visited yet and if wt in mapping is greater than the new wt tou we get better wt
                pq.push({neighbour.second,neighbour.first}); // priority queue  mai pehle node aata hn phr wt aata hn
                parent[neighbour.first] = curr.second;
                mp[neighbour.first] = neighbour.second;

            }
        }
    }
    return result;

}
int main (){
    int n,m;
    cin>>n>>m;
    gr.resize(n+1,list<pair<int,int>>());
    while(m--){
        int u,v,wt;
        cin>>u>>v>>wt;
        add_edge(u,v,wt);
    }
    int src;
    cin>>src;
    cout<<prims(src,n);
    return 0;
}