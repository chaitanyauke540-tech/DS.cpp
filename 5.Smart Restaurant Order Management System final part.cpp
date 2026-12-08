#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

void showMenu(int i=0){
    string menu[]={"1. Pizza","2. Burger","3. Pasta"};
    if(i==3)return;
    cout<<menu[i]<<"\n"; showMenu(i+1);
}
int main(){
    queue<string> orders;
    priority_queue<pair<int,string>> vip;
    stack<string> cancelled;
    int ch,priority; string order;
    do{
        cout<<"\n1.Show menu 2.New order 3.New VIP order 4.Serve VIP 5.Serve normal 6.Cancel order/store history 7.Last cancelled 0.Exit: ";
        cin>>ch;
        if(ch==1)showMenu();
        else if(ch==2){cout<<"Order name: ";cin>>order;orders.push(order);}
        else if(ch==3){cout<<"VIP order name: ";cin>>order;cout<<"Priority: ";cin>>priority;vip.push({priority,order});}
        else if(ch==4){if(vip.empty())cout<<"No VIP orders\n";else{cout<<"Preparing VIP order: "<<vip.top().second<<"\n";vip.pop();}}
        else if(ch==5){if(orders.empty())cout<<"No normal orders\n";else{cout<<"Preparing: "<<orders.front()<<"\n";orders.pop();}}
        else if(ch==6){cout<<"Cancelled order: ";cin>>order;cancelled.push(order);}
        else if(ch==7){if(cancelled.empty())cout<<"No cancelled orders\n";else cout<<"Last cancelled: "<<cancelled.top()<<"\n";}
    }while(ch!=0);
}
