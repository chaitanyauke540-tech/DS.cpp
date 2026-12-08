#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

int main(){
    queue<string> regular;
    priority_queue<pair<int,string>> priority;
    stack<string> history;
    int ch,kind; string customer;
    do{
        cout<<"\n1.Regular token 2.Priority token 3.Serve priority 4.Serve regular 5.Last served 6.Display history 0.Exit: ";
        cin>>ch;
        if(ch==1){cout<<"Customer name: ";cin>>customer;regular.push(customer);}
        else if(ch==2){cout<<"Customer name: ";cin>>customer;cout<<"Category (2=senior, 3=differently-abled): ";cin>>kind;priority.push({kind,customer});}
        else if(ch==3){
            if(priority.empty())cout<<"No priority customers\n";
            else{customer=priority.top().second;priority.pop();cout<<"Serving priority customer: "<<customer<<"\n";history.push(customer);}
        }else if(ch==4){
            if(regular.empty())cout<<"No regular customers\n";
            else{customer=regular.front();regular.pop();cout<<"Serving: "<<customer<<"\n";history.push(customer);}
        }else if(ch==5){if(history.empty())cout<<"No service history\n";else cout<<"Last served: "<<history.top()<<"\n";}
        else if(ch==6){stack<string> temp=history;while(!temp.empty()){cout<<temp.top()<<"\n";temp.pop();}}
    }while(ch!=0);
}
