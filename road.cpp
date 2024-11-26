#include<iostream>
#include<vector>
#include<stdio.h>
#include<cmath>
#include<cstring>
#include<queue>
#include <limits>
using namespace std;
const int MAX = numeric_limits<int>::max();
struct Node{
    int index;
    int len;
    Node(int a,int b){index=a;len=b;}
};
vector<Node>map[100001];
//int ans[100001]={INT_MAX};
/*
vector<int>S;
int Dij(int start,int end){
    if(start==end)return 0;
    //遍历每个节点
    while(start!=0){
        visit[start]=1;
        S.push_back(start);
        int tmp_min=1000000;
        int next_node=0;
        //遍历S-T的每条路径
        for(int j=0;j<S.size();j++){
            int now=S[j];
            for(int i=0;i<map[now].size();i++){
                int net=map[now][i].index;
                int len=map[now][i].len;
                if(visit[net]==0){
                    if(ans[net]==0)ans[net]=ans[start]+len;
                    else ans[net]=min(ans[net],ans[start]+len);
                    if(ans[net]<tmp_min){
                        tmp_min=ans[net];
                        next_node=net;
                    }
                }
                else continue;
            }
        }
            
        start=next_node;
    }
    return ans[end];
}
*/
/*
int BFS(int begin,int end){
    queue<Node>q;
    visit[begin]=1;
    for(int i=0;i<map[begin].size();i++){
        Node newnode(map[begin][i].index,map[begin][i].len,1);
        q.push(newnode);
        if(newnode.len==1)visit[newnode.index]=1;
        if(visit[end]==1)return newnode.ceng;

    }
    
    while(!q.empty()){
        Node now=q.front();
        q.pop();
        if(now.len!=1){
            Node newnode(now.index,now.len-1,now.ceng+1);
            q.push(newnode);
            if(newnode.len==1)visit[newnode.index]=1;
            if(visit[end]==1)return newnode.ceng;
        }
        else{
            for(int i=0;i<map[now.index].size();i++){
                if(visit[map[now.index][i].index]==0){
                    Node newnode(map[now.index][i].index,map[now.index][i].len,now.ceng+1);
                    q.push(newnode);
                    if(newnode.len==1)visit[newnode.index]=1;
                    if(visit[end]==1)return newnode.ceng;
                }
            }
        }
    }
    return 0;    
}*/
void bfs(int start, vector<int>& distances) {
    queue<int> q;
    q.push(start);
    distances[start] = 0;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        for (const auto& net : map[node]) {
            int nextNode = net.index;
            int weight = net.len;

            if (distances[nextNode] > distances[node] + weight) {
                distances[nextNode] = distances[node] + weight;
                q.push(nextNode);
            }
        }
    }
}
int main(){
    //std::ios::sync_with_stdio(false);
    int n,m,q;
    cin>>n>>m>>q;
    int a,b,c;
    for(int i=0;i<m;i++){
        scanf("%d %d %d",&a,&b,&c);
        //cin>>a>>b>>c;
        map[a].push_back(Node(b,c));
        map[b].push_back(Node(a,c));
    }
    int start,end;
    for(int i=0;i<q;i++){
        scanf("%d %d",&start,&end);
        //cin>>start>>end;
        vector<int> distances(n + 1, MAX);
        bfs(start,distances);

        cout << distances[end] << endl;
        //memset(ans,INT_MAX,sizeof(ans));
    }
}


#include <iostream>  
#include <vector>  
#include <queue>  
#include <tuple>  
#include <climits>  
  
using namespace std;  
  
typedef tuple<int, int, int> Tuple; // (distance, vertex, origin_vertex)  
  
// 比较函数，用于优先队列  
struct Compare {  
    bool operator()(const Tuple& a, const Tuple& b) {  
        return get<0>(a) > get<0>(b); // 最小堆，按距离升序排列  
    }  
};  
  
int main() {  
    std::ios::sync_with_stdio(false);
    int n, m, q;  
    cin >> n >> m >> q;  
  
    vector<vector<pair<int, int>>> adj(n + 1); // 邻接表，存储边和权重  
    for (int i = 0; i < m; ++i) {  
        int u, v, w;  
        cin >> u >> v >> w; 
        //scanf("%d %d %d",&u,&v,&w); 
        adj[u].emplace_back(v, w);  
        adj[v].emplace_back(u, w); // 无向图  
    }  
  
    vector<int> distances(n + 1, INT_MAX); // 存储从源点到每个点的最短距离  
  
    // 处理每个查询  
    for (int i = 0; i < q; ++i) {  
        int s, t;  
        cin >> s >> t;  
        //scanf("%d %d",&s,&t);
        // 重置距离数组  
        fill(distances.begin(), distances.end(), INT_MAX);  
        distances[s] = 0;  
  
        // 优先队列，用于 Dijkstra 算法  
        priority_queue<Tuple, vector<Tuple>, Compare> pq;  
        pq.emplace(0, s, -1); // (distance, vertex, origin_vertex)  
  
        while (!pq.empty()) {  
            // 使用 std::get 访问元组中的元素  
            int d = std::get<0>(pq.top());  
            int u = std::get<1>(pq.top());  
            int origin = std::get<2>(pq.top());  
            pq.pop();  
        
            if (d > distances[u]) continue; // 如果已经有更短的路径到达 u，则跳过  
        
            // 使用基于迭代器的循环遍历邻接表  
            for (const auto& edge : adj[u]) {  
                int v = edge.first;  
                int w = edge.second;  
                int new_d = d + w;  
                if (new_d < distances[v]) {  
                    distances[v] = new_d;  
                    pq.emplace(new_d, v, u); // 将新的距离和节点加入优先队列  
                }  
            }  
        }  
        // 输出从 s 到 t 的最短距离  
        cout << distances[t] << endl; 
        //printf("%d\n",distances[t]) ;
    }  
  
    return 0;  
}