#include<iostream>
#include<stdio.h>
#include<sstream>
using namespace std;
class Book{
public:
    int idx;
    Book*pre;
    Book*net;
    Book(){idx=0;pre=nullptr;net=nullptr;}
    Book(int idx,Book*p,Book*n){
        this->idx=idx;
        pre=p;
        net=n;
    }
    Book* search(Book** library_ptr, unsigned int idx) {
        if (*library_ptr == nullptr) return nullptr;
        if ((*library_ptr)->idx == idx) return *library_ptr;
        Book*now=*library_ptr;
        while(now->idx <= idx) {
            now=now->net;
            if(now->idx==idx)return now;
        }
        return now;
    }


    bool give(Book**head,int idx){//借书
        Book*find=search(head,idx);
        if(find!=nullptr){
            if(find->idx==idx){
                if(find==*head){
                    *head = find->net;   
                    if((*head)->pre!=nullptr) (*head)->pre = nullptr; 
                }else{
                    find->pre->net=find->net;
                    find->net->pre=find->pre;
                }
                delete find;
                return 1;
            }
        }
    }
    
    bool get(Book**head,int idx){//还书
        Book*find=search(head,idx);
        if(find==nullptr||find->idx!=idx){
            if(find==*head){
                Book*newbook=new Book;
                newbook->idx=idx;
                newbook->net=find;
                newbook->pre=find->pre;
                newbook->net->pre=newbook;
                *head=newbook;
                return 1;
            }
            if(find==nullptr){
                Book*newbook=new Book;
                newbook->idx=idx;
                newbook->net=find;
                newbook->pre=find->pre;
                *head=newbook;
                return 1;
            }
            Book*newbook=new Book;
            newbook->idx=idx;
            newbook->net=find;
            newbook->pre=find->pre;
            newbook->pre->net=newbook;
            newbook->net->pre=newbook;
            return 1;
        }
        return 0;
    }

};

int main(){
    int a,first=1;
    Book*head=new Book;
    head->net=nullptr;
    head->pre=nullptr;
    Book*now=head;
    string line; 
    getline(cin, line);  
    istringstream iss(line);  
    
    while(iss>>a){
        if(first){
            now->idx=a;
            now->pre=nullptr;
            now->net=nullptr;
            first=0;
        }
        else{
            Book*newbook=new Book;
            newbook->idx=a;
            newbook->pre=now;
            newbook->pre->net=newbook;
            newbook->net=nullptr;
            now=newbook;
        }
    }
    int n,pos,num;
    int j=0;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>pos>>num;
        if(pos==1)cout<<(*head).search(&head,num);
        if(pos==2)cout<<(*head).give(&head,num);
        if(pos==3)cout<<(*head).get(&head,num);
    }
    delete head;
    delete now;
    return 0;
}

/*
#include<iostream>
#include<stdio.h>
#include<vector>
#include<algorithm>
#include<string.h>
#include <sstream> 
using namespace std;
int binarySearch(vector<int>& arr, int target) {  
    int left = 0;  
    int right = arr.size() - 1;  
  
    while (left <= right) {  
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {  
            return mid;  
        } else if (arr[mid] < target) {  
            left = mid + 1;   
        } else {  
            right = mid - 1; 
        }  
    }  
  
    return -1;   
}  
int binarySearch2(vector<int>& arr, int target) {  
    int left = 0;  
    int right = arr.size() - 1;  
    int mid ;

    while (left <= right) {  
        mid = left + (right - left) / 2;
        if (arr[mid] == target) {  
            return mid;  
        } else if (arr[mid] < target) {  
            left = mid + 1;   
        } else {  
            right = mid - 1; 
        }  
    }  
  
    return mid;   
}  
int main(){
    int a;
    vector<int>book;
    string ans,line; 
    getline(cin, line);  
    istringstream iss(line);  
    while (iss >> a) 
	{ 
	    book.push_back(a);  
	}
    int n,pos,num;
    cin>>n;
    for(int i=0;i<n;i++){
        scanf("%d %d",&pos,&num);
        int site=binarySearch(book,num);
        if(pos==1){
            if(site!=-1)ans+="1";
            else ans+="0";
        }
        if(pos==2){
            if(site!=-1){
                book.erase(book.begin()+site);
                ans+="1";
            }
            else ans+="0";
        }
        if(pos==3){
            if(site==-1){
                int site2=binarySearch2(book,num);
                book.insert(book.begin()+site2,num);
                ans+="1";
            }
            else ans+="0";
        }
    }
    cout<<ans;
    return 0;
}
*/