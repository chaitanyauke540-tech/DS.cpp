#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Patient{int id;string name;int age;Patient* next;};
const int SIZE=10;
vector<pair<int,string>> table[SIZE];
int hashID(int id){return id%SIZE;}
void hashAdd(int id,string name){table[hashID(id)].push_back({id,name});}
void hashDelete(int id){auto &v=table[hashID(id)];for(auto it=v.begin();it!=v.end();++it)if(it->first==id){v.erase(it);return;}}
void hashSearch(int id){for(auto x:table[hashID(id)])if(x.first==id){cout<<"Hash result: "<<x.second<<"\n";return;}cout<<"Patient ID not found in hash table\n";}
int main(){
    Patient* head=nullptr;int ch,id,age;string name;
    do{
        cout<<"\n1.Register 2.Update age 3.Discharge 4.Search ID 5.Display all 0.Exit: ";cin>>ch;
        if(ch==1){
            cout<<"ID age name: ";cin>>id>>age>>name;
            Patient* p=new Patient{id,name,age,head};head=p;hashAdd(id,name);
        }else if(ch==2){
            cout<<"Patient ID: ";cin>>id;Patient*p=head;
            while(p&&p->id!=id)p=p->next;
            if(p){cout<<"New age: ";cin>>p->age;cout<<"Updated\n";}else cout<<"Not found\n";
        }else if(ch==3){
            cout<<"Patient ID: ";cin>>id;Patient *p=head,*prev=nullptr;
            while(p&&p->id!=id){prev=p;p=p->next;}
            if(!p)cout<<"Not found\n";
            else{if(prev)prev->next=p->next;else head=p->next;delete p;hashDelete(id);cout<<"Discharged\n";}
        }else if(ch==4){cout<<"ID: ";cin>>id;hashSearch(id);}
        else if(ch==5){for(Patient*p=head;p;p=p->next)cout<<p->id<<" "<<p->name<<" Age:"<<p->age<<"\n";}
    }while(ch!=0);
    while(head){Patient*t=head;head=head->next;delete t;}
}
