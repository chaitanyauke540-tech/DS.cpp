#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Student { int roll; string name, program; float marks; };

int main() {
    Student s[100]; int n=0, ch, roll;
    do {
        cout << "\n1.Add 2.Update 3.Delete 4.Search 5.Merit list 6.Display 0.Exit: ";
        cin >> ch;
        if (ch==1 && n<100) {
            cout<<"Roll: "; cin>>s[n].roll; cin.ignore();
            cout<<"Name: "; getline(cin,s[n].name);
            cout<<"Program: "; getline(cin,s[n].program);
            cout<<"Total marks: "; cin>>s[n].marks; n++;
        } else if(ch==2) {
            cout<<"Roll to update: "; cin>>roll; bool f=false;
            for(int i=0;i<n;i++) if(s[i].roll==roll) {
                cout<<"New marks: "; cin>>s[i].marks; f=true; break;
            }
            cout<<(f?"Updated":"Student not found")<<"\n";
        } else if(ch==3) {
            cout<<"Roll to delete: "; cin>>roll; int i;
            for(i=0;i<n && s[i].roll!=roll;i++);
            if(i==n) cout<<"Not found\n";
            else { for(int j=i;j<n-1;j++) s[j]=s[j+1]; n--; cout<<"Deleted\n"; }
        } else if(ch==4) {
            cout<<"Roll to search: "; cin>>roll; bool f=false;
            for(int i=0;i<n;i++) if(s[i].roll==roll) {
                cout<<s[i].roll<<" "<<s[i].name<<" "<<s[i].program<<" "<<s[i].marks<<"\n"; f=true;
            }
            if(!f) cout<<"Not found\n";
        } else if(ch==5) {
            sort(s,s+n,[](Student a,Student b){return a.marks>b.marks;});
            cout<<"MERIT LIST\n";
            for(int i=0;i<n;i++) cout<<i+1<<". "<<s[i].name<<" - "<<s[i].marks<<"\n";
        } else if(ch==6) {
            for(int i=0;i<n;i++) cout<<s[i].roll<<" "<<s[i].name<<" "<<s[i].marks<<"\n";
        }
    } while(ch!=0);
}
