#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Product { int id, quantity; string name, category, expiry; double price; };

int main() {
    Product p[100]; int n=0,ch,id,choice;
    do {
        cout<<"\n1.Add 2.Update quantity 3.Delete 4.Search 5.Sort 6.Display 0.Exit: ";
        cin>>ch;
        if(ch==1 && n<100) {
            cout<<"ID: ";cin>>p[n].id;cin.ignore();
            cout<<"Name: ";getline(cin,p[n].name);
            cout<<"Category: ";getline(cin,p[n].category);
            cout<<"Price and quantity: ";cin>>p[n].price>>p[n].quantity;cin.ignore();
            cout<<"Expiry (YYYY-MM-DD): ";getline(cin,p[n].expiry);n++;
        } else if(ch==2) {
            cout<<"Product ID: ";cin>>id;bool f=false;
            for(int i=0;i<n;i++) if(p[i].id==id){cout<<"New quantity: ";cin>>p[i].quantity;f=true;break;}
            cout<<(f?"Updated":"Not found")<<"\n";
        } else if(ch==3) {
            cout<<"ID: ";cin>>id;int i;
            for(i=0;i<n && p[i].id!=id;i++);
            if(i==n) cout<<"Not found\n";
            else {for(int j=i;j<n-1;j++)p[j]=p[j+1];n--;cout<<"Deleted\n";}
        } else if(ch==4) {
            cout<<"ID: ";cin>>id;bool f=false;
            for(int i=0;i<n;i++)if(p[i].id==id){cout<<p[i].name<<" Price:"<<p[i].price<<" Qty:"<<p[i].quantity<<" Expiry:"<<p[i].expiry<<"\n";f=true;}
            if(!f)cout<<"Not found\n";
        } else if(ch==5) {
            cout<<"Sort by 1.Price 2.Quantity 3.Expiry: ";cin>>choice;
            if(choice==1)sort(p,p+n,[](Product a,Product b){return a.price<b.price;});
            if(choice==2)sort(p,p+n,[](Product a,Product b){return a.quantity<b.quantity;});
            if(choice==3)sort(p,p+n,[](Product a,Product b){return a.expiry<b.expiry;});
            cout<<"Sorted\n";
        } else if(ch==6) {
            for(int i=0;i<n;i++)cout<<p[i].id<<" "<<p[i].name<<" "<<p[i].category<<" Rs."<<p[i].price<<" Qty:"<<p[i].quantity<<" Exp:"<<p[i].expiry<<"\n";
        }
    }while(ch!=0);
}
