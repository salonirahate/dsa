// #include<iostream>
// #include<stack>
// #include<vector>
// #include<queue>
// using namespace std;

// int n;
// vector<vector<int>>graph;
// vector<int>visited;


// void inputgraph(){
//     cout<<"Enter the size of no of nodes:";
//     cin>>n;
//     graph.resize(n);

//     int e;
//     cout<<"Enter the no. of edges :";
//     cin>>e;

//     cout<<"enter the edge in the form(1 2)";
//     for(int i=0;i<e;i++){
//         int u;
//         int v;
//         cin>>u>>v;

//         graph[u].push_back(v);
//         graph[v].push_back(u);
//     }

// }

// void dfs(int start){
//     visited.assign(n,false);
//     stack<int>s;
//     s.push(start);

//     while(!s.empty()){
//      int node=s.top();
//      s.pop();

//      if(!visited[node]){
//         cout<<node<<" ";
//         visited[node]=true;

//         for(int i=graph[node].size()-1;i>=0;i--){
//             if(!visited[graph[node][i]]){
//                 s.push(graph[node][i]);
//             }
//         }
//      }
//     } cout<<" ";

// }

// void bfs(int start){
//     visited.assign(n,false);
//     queue<int>q;
//     q.push(start);

//     while(!q.empty()){
//         int node=q.front();
//         q.pop();
//         cout<<node<<" ";
//         if(!visited[node]){
//             visited[node]=true;
//         }
//         for(int neighbour : graph[node]){
//             if(!visited[neighbour]){
//                 q.push(neighbour);
//             }

//         }
//     } cout<<endl;;


// }

// int main(){
//     inputgraph();
    
//     int start;
//     cout<<"Enter the starting node ";
//     cin>>start;
    
//     dfs(start);
//     bfs(start);

//     return 0;
// }



#include<iostream>
#include<vector>
#include<queue>
using namespace std;
int main(){
int n;
cout<<"Enter the no. of student in the class:";
cin>>n;
    vector<int>marks(n);

    for(int i=0;i<n;i++){
        cout<<"Enter the marks of student "<<i+1<<":"<<endl;
        cin>>marks[i];

    }

    priority_queue<int>maxheap;
    priority_queue<int,vector<int>,greater<int>>minheap;

    for(int i=0;i<n;i++){
        maxheap.push(marks[i]);
        minheap.push(marks[i]);

    }


    cout<<"maxMarks:"<<maxheap.top();
    cout<<"minMarks:"<<minheap.top();






    return 0;
}


