#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

void ivr(int level=1) {
    if(level>3){cout<<"You reached the support desk.\n";return;}
    int op;
    cout<<"IVR level "<<level<<": 1. Continue to next option 0. Return\n";
    cin>>op;
    if(op==1) ivr(level+1);
}
int main(){
    queue<string> calls;
    priority_queue<pair<int,string>> urgent; // larger priority number served first
    stack<string> resolved;
    int ch,pr; string name;
    do{
        cout<<"\n1.New normal call 2.New urgent request 3.Serve urgent 4.Serve normal 5.Resolve/store 6.Last resolved 7.IVR 0.Exit: ";
        cin>>ch;
        if(ch==1){cout<<"Caller: ";cin>>name;calls.push(name);}
        else if(ch==2){cout<<"Request: ";cin>>name;cout<<"Priority (higher number = more urgent): ";cin>>pr;urgent.push({pr,name});}
        else if(ch==3){if(urgent.empty())cout<<"No urgent request\n";else{cout<<"Serving "<<urgent.top().second<<"\n";urgent.pop();}}
        else if(ch==4){if(calls.empty())cout<<"No calls waiting\n";else{cout<<"Serving "<<calls.front()<<"\n";calls.pop();}}
        else if(ch==5){cout<<"Resolved request name: ";cin>>name;resolved.push(name);}
        else if(ch==6){if(resolved.empty())cout<<"No history\n";else cout<<"Most recently resolved: "<<resolved.top()<<"\n";}
        else if(ch==7)ivr();
    }while(ch!=0);
}
