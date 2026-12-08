#include <iostream>
#include <string>
using namespace std;
struct Product{int id,qty;string name;double price;Product*next;};
const int SIZE=101;
int key[SIZE]; string value[SIZE]; bool used[SIZE]={false};
int h(int id){return id%SIZE;}
void put(int id,string name){int i=h(id);while(used[i]&&key[i]!=id)i=(i+1)%SIZE;used[i]=true;key[i]=id;value[i]=name;}
void eraseHash(int id){int i=h(id),start=i;while(used[i]){if(key[i]==id){used[i]=false;return;}i=(i+1)%SIZE;if(i==start)break;}}
void findHash(int id){int i=h(id),start=i;while(used[i]){if(key[i]==id){cout<<"Found: "<<value[i]<<"\n";return;}i=(i+1)%SIZE;if(i==start)break;}cout<<"Product not found\n";}
int main(){
 Product*head=nullptr;int ch,id,qty;string name;double price;
 do{
  cout<<"\n1.Add 2.Update 3.Remove 4.Search ID 5.Display 0.Exit: ";cin>>ch;
  if(ch==1){cout<<"ID name price quantity: ";cin>>id>>name>>price>>qty;head=new Product{id,qty,name,price,head};put(id,name);}
  else if(ch==2){cout<<"ID and new quantity: ";cin>>id>>qty;Product*p=head;while(p&&p->id!=id)p=p->next;if(p){p->qty=qty;cout<<"Updated\n";}else cout<<"Not found\n";}
  else if(ch==3){cout<<"ID: ";cin>>id;Product*p=head,*prev=nullptr;while(p&&p->id!=id){prev=p;p=p->next;}if(!p)cout<<"Not found\n";else{if(prev)prev->next=p->next;else head=p->next;delete p;eraseHash(id);cout<<"Removed\n";}}
  else if(ch==4){cout<<"ID: ";cin>>id;findHash(id);}
  else if(ch==5){for(Product*p=head;p;p=p->next)cout<<p->id<<" "<<p->name<<" Rs."<<p->price<<" Qty:"<<p->qty<<"\n";}
 }while(ch!=0);
 while(head){Product*t=head;head=head->next;delete t;}
}
