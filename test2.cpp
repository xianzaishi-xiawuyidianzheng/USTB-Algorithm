#include <iostream>  
#include <vector>  
#include <unordered_map>  
using namespace std;  
int ans[2]; 
int main() {  
    int N;  
    cin >> N; 
    vector<int> chopsticks(2*N-2); 
    for (int i = 0; i < 2*N-2; i++) {  
        cin >> chopsticks[i];  
    }  
  
    unordered_map<int, int>tongji;  
    for (int i=0;i<2*N-2;i++) {  
        tongji[chopsticks[i]]++;
    }  
  
    int i=-1;
    for (auto it = tongji.begin(); it != tongji.end()&&i<1; ++it) {  
        if(it->second%2==1)  ans[++i]=it->first;
    }
    if(ans[0]<ans[1])cout<<ans[0]<<endl<<ans[1];
    else cout<<ans[1]<<endl<<ans[0];
    return 0;  
}
